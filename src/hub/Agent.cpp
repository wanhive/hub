/*
 * Agent.cpp
 *
 * Wanhive Agent
 *
 *
 * Copyright (C) 2019 Amit Kumar (amitkriit@gmail.com)
 * This program is part of the Wanhive IoT Platform.
 *
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#include "Agent.h"
#include "Protocol.h"
#include "../base/common/Logger.h"
#include "../base/unix/Time.h"
#include "../util/commands.h"
#include "../util/Random.h"

namespace {

enum {
	WHC_IDENTIFY,
	WHC_AUTHENTICATE,
	WHC_BOOTSTRAP,
	WHC_ROOT,
	WHC_TOKEN,
	WHC_AUTHORIZE,
	WHC_ERROR,
	WHC_REGISTERED,
	WHC_FATAL
};

}  // namespace

namespace wanhive {

Agent::Agent(unsigned long long uid, const char *path) noexcept :
		DynamicHub { uid, path } {
	clear();
}

Agent::~Agent() {

}

void Agent::expel(Watcher *w) noexcept {
	if (w == boot.auth) {
		boot.auth = nullptr;
	} else if (w == boot.node) {
		boot.node = nullptr;
		boot.connected = false;
	}

	Hub::expel(w);
}

void Agent::configure(void *arg) {
	try {
		DynamicHub::configure(arg);
		auto &conf = Identity::getOptions();

		ctx.passkey = conf.getBoolean("AGENT", "passkey");
		auto password = conf.getString("AGENT", "password", "");
		auto rounds = conf.getNumber("AGENT", "rounds");
		setPassword((const unsigned char*) password, strlen(password), rounds);

		ctx.timeout = conf.getNumber("AGENT", "timeout", 5000);
		ctx.pause = conf.getNumber("AGENT", "pause", 10000);

		auto mask = Hub::redact();
		WH_LOG_DEBUG(
				"\nPASSKEY=%s, PASSWORD='%s', HASH_ROUNDS=%u,\n" "IO_TIMEOUT=%ums, RETRY_INTERVAL=%ums\n",
				WH_BOOLF(ctx.passkey),
				WH_MASK_STR(mask, (const char *)ctx.password),
				WH_MASK_NUM(mask, ctx.rounds), ctx.timeout, ctx.pause);
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Agent::restore() noexcept {
	clear();
	DynamicHub::restore();
}

void Agent::maintain() noexcept {
	switch (getStage()) {
	case WHC_IDENTIFY:
		connectToAuthenticator();
		break;
	case WHC_AUTHENTICATE:
		if (boot.timer.elapsed(ctx.timeout)) {
			setStage(WHC_ERROR);
		}
		break;
	case WHC_BOOTSTRAP:
		connectToOverlay();
		break;
	case WHC_ROOT:
	case WHC_TOKEN:
	case WHC_AUTHORIZE:
		if (boot.timer.elapsed(ctx.timeout)) {
			setStage(WHC_ERROR);
		}
		break;
	case WHC_ERROR:
		if (boot.timer.elapsed(ctx.pause)) {
			setStage(WHC_IDENTIFY);
		}
		break;
	case WHC_REGISTERED:
		if (!boot.node) {
			setStage(WHC_ERROR);
		}
		break;
	default:
		Hub::cancel();
		break;
	}
}

void Agent::route(Message *message) noexcept {
	auto origin = message->getOrigin();
	auto source = message->getSource();
	auto command = message->getCommand();
	auto qualifier = message->getQualifier();
	//Prevents replay (UID is the sink)
	message->setDestination(getUid());
	switch (command) {
	case WH_CMD_NULL:
		if (isStage(WHC_ERROR) || isStage(WHC_REGISTERED) || isStage(WHC_FATAL)
				|| !boot.auth) {
			//Bad message
		} else if (origin != boot.auth->getUid()) {
			//Bad message
		} else if (!(source == 0 || source == getUid())) {
			//Bad message
		} else if (qualifier == WH_QLF_IDENTIFY) {
			processIdentificationResponse(message);
		} else if (qualifier == WH_QLF_AUTHENTICATE) {
			processAuthenticationResponse(message);
		} else {
			//Unsupported message
		}
		break;
	case WH_CMD_BASIC:
		if (isStage(WHC_ERROR) || isStage(WHC_REGISTERED) || isStage(WHC_FATAL)
				|| (isExternalAuthEnabled() && !boot.auth)) {
			//Bad message
		} else if (!((boot.node && origin == boot.node->getUid())
				|| (boot.auth && origin == boot.auth->getUid()))) {
			//Bad message
		} else if (!(source == 0 || source == getUid())) {
			//Bad message
		} else if (qualifier == WH_QLF_REGISTER) {
			processRegistrationResponse(message);
		} else if (qualifier == WH_QLF_TOKEN) {
			processTokenResponse(message);
		} else if (qualifier == WH_QLF_FINDROOT) {
			processFindRootResponse(message);
		} else {
			//Unsupported message
		}
		break;
	default:
		//Unsupported message
		break;
	}
}

bool Agent::connected() const noexcept {
	return boot.connected;
}

void Agent::setPassword(const unsigned char *password, unsigned int length,
		unsigned int rounds) noexcept {
	if (password && length) {
		length = Twiddler::min(length, sizeof(ctx.password)); //trim
		::memcpy(ctx.password, password, length);
		ctx.passwordLength = length;
		ctx.rounds = rounds;
	} else {
		::memset(ctx.password, 0, sizeof(ctx.password));
		ctx.passwordLength = 0;
		ctx.rounds = 0;
	}
}

unsigned int Agent::cycle() const noexcept {
	auto p = Hub::period();
	if (p.once && p.interval) {
		return p.interval;
	} else {
		return 0;
	}
}

double Agent::timestamp() const noexcept {
	double seconds { };
	Time::now(CLOCK_REALTIME, seconds);
	return seconds;
}

bool Agent::subscribe(unsigned int topic) noexcept {
	if (topic > Topic::MAX_ID) {
		return false;
	}

	auto message = Message::create();
	if (message) {
		MessageHeader header;
		header.setAddress(0, 0);
		header.setControl(Message::HLEN, 0, topic);
		header.setContext(WH_CMD_MULTICAST, WH_QLF_SUBSCRIBE, WH_AQLF_REQUEST);
		message->putHeader(header);
		if (forward(message)) {
			return true;
		} else {
			Message::recycle(message);
			return false;
		}
	} else {
		return false;
	}
}

bool Agent::unsubscribe(unsigned int topic) noexcept {
	if (topic > Topic::MAX_ID) {
		return true;
	}

	auto message = Message::create();
	if (message) {
		MessageHeader header;
		header.setAddress(0, 0);
		header.setControl(Message::HLEN, 0, topic);
		header.setContext(WH_CMD_MULTICAST, WH_QLF_UNSUBSCRIBE,
				WH_AQLF_REQUEST);
		message->putHeader(header);
		if (forward(message)) {
			return true;
		} else {
			Message::recycle(message);
			return false;
		}
	} else {
		return false;
	}
}

bool Agent::subscribe(const Message *message,
		unsigned int &topic) const noexcept {
	if (message && (message->getSource() == 0)
			&& message->checkContext(WH_CMD_MULTICAST, WH_QLF_SUBSCRIBE,
					WH_AQLF_ACCEPTED)) {
		topic = message->getSession();
		return true;
	} else {
		return false;
	}
}

bool Agent::unsubscribe(const Message *message,
		unsigned int &topic) const noexcept {
	if (message && (message->getSource() == 0)
			&& message->checkContext(WH_CMD_MULTICAST, WH_QLF_UNSUBSCRIBE,
					WH_AQLF_ACCEPTED)) {
		topic = message->getSession();
		return true;
	} else {
		return false;
	}
}

void Agent::connectToAuthenticator() noexcept {
	Socket *s { };
	try {
		//-----------------------------------------------------------------
		//Check for consistency
		if (!isStage(WHC_IDENTIFY)) {
			throw Exception(EX_STATE);
		}

		if (!isExternalAuthEnabled()) {
			WH_LOG_DEBUG("Initiating local authentication");
			setStage(WHC_BOOTSTRAP);
			return;
		}
		//-----------------------------------------------------------------
		//Check for timed-out connection
		if (boot.auth) {
			if (boot.auth->aged(ctx.timeout)) {
				WH_LOG_DEBUG("Connection timed out");
				disable(boot.auth);
			}
			return;
		}
		//-----------------------------------------------------------------
		//Load the identifiers list if necessary
		if (!boot.ids.hasSpace()) {
			loadIdentifiers(true);
		}
		//-----------------------------------------------------------------
		//Get the next identifier to probe
		unsigned long long id;
		if (!boot.ids.get(id)) {
			setStage(WHC_ERROR);
			throw Exception(EX_RESOURCE);
		}
		//-----------------------------------------------------------------
		//Establish new connection
		NameInfo ni;
		Identity::getAddress(id, ni);
		s = new Socket(ni);
		s->setUid(id);
		if (ctx.passkey) {
			s->publish(createTokenRequest(true));
		} else {
			s->publish(createIdentificationRequest());
		}
		attach(s, IO_WR, WATCHER_ACTIVE);
		boot.auth = s;
		WH_LOG_DEBUG("Contacting authentication node %llu",
				boot.auth->getUid());
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		delete s;
	}
}

void Agent::connectToOverlay() noexcept {
	Socket *s { };
	try {
		//-----------------------------------------------------------------
		//Check for consistency
		if (!isStage(WHC_BOOTSTRAP)) {
			throw Exception(EX_STATE);
		}
		//-----------------------------------------------------------------
		//Check for timed-out connection
		if (boot.node) {
			if (boot.node->aged(ctx.timeout)) {
				WH_LOG_DEBUG("Connection timed out");
				disable(boot.node);
			}
			return;
		}
		//-----------------------------------------------------------------
		//Load the identifiers list if necessary
		if (!boot.ids.hasSpace()) {
			loadIdentifiers(false);
		}
		//-----------------------------------------------------------------
		//Get the next identifier to probe
		unsigned long long id;
		if (!boot.ids.get(id)) {
			setStage(WHC_ERROR);
			throw Exception(EX_RESOURCE);
		}
		//-----------------------------------------------------------------
		//Establish new connection
		NameInfo ni;
		Identity::getAddress(id, ni);
		s = new Socket(ni);
		s->setUid(id);
		s->publish(createFindRootRequest());
		attach(s, IO_WR, WATCHER_ACTIVE);
		boot.node = s;
		WH_LOG_DEBUG("Contacting bootstrap node %llu", boot.node->getUid());
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		delete s;
	}
}

void Agent::initAuthentication() noexcept {
	try {
		if (!isStage(WHC_AUTHENTICATE) || !boot.auth) {
			throw Exception(EX_STATE);
		} else {
			if (ctx.passkey) {
				auto msg = createRegistrationRequest(true);
				msg->setDestination(boot.auth->getUid());
				Hub::forward(msg);
			} else {
				//Message destination is correctly set
				Hub::forward(createAuthenticationRequest());
			}
			WH_LOG_DEBUG("Authentication initiated");
		}

	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		setStage(WHC_ERROR);
	}
}

void Agent::findRoot() noexcept {
	Socket *s { };
	bool fresh { };
	try {
		if (!isStage(WHC_ROOT) || !boot.node) {
			throw Exception(EX_STATE);
		} else if (boot.root == boot.node->getUid()) {
			fresh = false;
			WH_LOG_DEBUG("Found the root node [%llu]", boot.root);
		} else {
			fresh = true;
			NameInfo ni;
			Identity::getAddress(boot.root, ni);
			s = new Socket(ni);
			s->setUid(boot.root);
			WH_LOG_DEBUG("Connecting with the root node [%llu]", boot.root);
		}
		//-----------------------------------------------------------------
		auto msg = createTokenRequest(false);
		if (fresh) {
			s->publish(msg);
			attach(s, IO_WR, WATCHER_ACTIVE);
			//Swap and disable
			auto w = boot.node;
			boot.node = s;
			disable(w);
		} else {
			msg->setDestination(boot.node->getUid());
			Hub::forward(msg);
		}
		//-----------------------------------------------------------------
		setStage(WHC_TOKEN);
		WH_LOG_DEBUG("Requesting session key");
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		delete s;
		setStage(WHC_ERROR);
	}
}

void Agent::initAuthorization() noexcept {
	try {
		if (!isStage(WHC_AUTHORIZE) || !boot.node
				|| (isExternalAuthEnabled() && !boot.auth)) {
			throw Exception(EX_STATE);
		} else if (boot.auth) {
			auto msg = createRegistrationRequest(false);
			msg->setDestination(boot.auth->getUid());
			Hub::forward(msg);
			WH_LOG_DEBUG("Initiating authorization");
		} else {
			auto msg = createRegistrationRequest(true);
			msg->setDestination(boot.node->getUid());
			Hub::forward(msg);
			WH_LOG_DEBUG("Initiating registration");
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		setStage(WHC_ERROR);
	}
}

Message* Agent::createIdentificationRequest() {
	try {
		Message *msg { };
		Data nonce;
		if (!boot.verifier.nonce(nonce)) {
			throw Exception(EX_SECURITY);
		} else if (!(msg = Protocol::createIdentificationRequest(
				{ getUid(), 0 }, nonce, 0))) {
			throw Exception(EX_MEMORY);
		} else {
			return msg;
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Agent::processIdentificationResponse(const Message *msg) noexcept {
	Data salt;
	Data nonce;
	if (!isStage(WHC_IDENTIFY)) {
		setStage(WHC_ERROR);
	} else if (!boot.auth || msg->getOrigin() != boot.auth->getUid()) {
		setStage(WHC_ERROR);
	} else if (!Protocol::processIdentificationResponse(msg, salt, nonce)) {
		setStage(WHC_ERROR);
	} else {
		Data password { ctx.password, ctx.passwordLength };
		auto f = boot.verifier.scramble(getUid(), password, salt, nonce,
				ctx.rounds);
		if (!f) {
			setStage(WHC_ERROR);
		} else {
			WH_LOG_DEBUG("Identification succeeded");
			setStage(WHC_AUTHENTICATE);
			initAuthentication();
		}
	}
}

Message* Agent::createAuthenticationRequest() {
	try {
		Message *msg { };
		Data proof;
		if (!boot.auth) {
			throw Exception(EX_OPERATION);
		} else if (!boot.verifier.userProof(proof)) {
			throw Exception(EX_STATE);
		} else if (!(msg = Protocol::createAuthenticationRequest(
				{ 0, boot.auth->getUid() }, proof, 0))) {
			throw Exception(EX_MEMORY);
		} else {
			return msg;
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Agent::processAuthenticationResponse(const Message *msg) noexcept {
	Data proof;
	if (!isStage(WHC_AUTHENTICATE)) {
		setStage(WHC_ERROR);
	} else if (!boot.auth || msg->getOrigin() != boot.auth->getUid()) {
		setStage(WHC_ERROR);
	} else if (!Protocol::processAuthenticationResponse(msg, proof)) {
		setStage(WHC_ERROR);
	} else if (!boot.verifier.verify(proof)) {
		setStage(WHC_ERROR);
	} else {
		WH_LOG_DEBUG("Authentication succeeded");
		setStage(WHC_BOOTSTRAP);
	}
}

Message* Agent::createFindRootRequest() {
	try {
		auto msg = Protocol::createFindRootRequest( { 0, 0 }, getUid(), 0);
		if (msg) {
			return msg;
		} else {
			throw Exception(EX_MEMORY);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Agent::processFindRootResponse(const Message *msg) noexcept {
	uint64_t root { };
	if (!isStage(WHC_BOOTSTRAP)) {
		setStage(WHC_ERROR);
	} else if (!boot.node || msg->getOrigin() != boot.node->getUid()) {
		setStage(WHC_ERROR);
	} else if (!Protocol::processFindRootResponse(msg, getUid(), root)) {
		setStage(WHC_ERROR);
	} else {
		boot.root = root;
		setStage(WHC_ROOT);
		findRoot();
	}
}

Message* Agent::createTokenRequest(bool verify) {
	try {
		uint64_t rnd[2];
		Random prng;
		prng.bytes(rnd, sizeof(rnd));
		generateNonce(boot.hf, rnd[0], rnd[1], &boot.nonce);
		verify = verify && verifyHost();
		auto msg = Protocol::createTokenRequest( { 0, 0 },
				{ verify ? getPKI() : nullptr, &boot.nonce }, nullptr);
		if (msg) {
			return msg;
		} else {
			throw Exception(EX_MEMORY);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Agent::processTokenResponse(const Message *msg) noexcept {
	if (ctx.passkey && isStage(WHC_IDENTIFY) && boot.auth
			&& msg->getOrigin() == boot.auth->getUid()
			&& msg->verify((verifyHost() ? getPKI() : nullptr))
			&& Protocol::processTokenResponse(msg, &boot.nonce)) {
		WH_LOG_DEBUG("Token received");
		setStage(WHC_AUTHENTICATE);
		initAuthentication();
	} else if (!isStage(WHC_TOKEN)) {
		setStage(WHC_ERROR);
	} else if (!boot.node || msg->getOrigin() != boot.node->getUid()) {
		setStage(WHC_ERROR);
	} else if (!msg->verify((verifyHost() ? getPKI() : nullptr))) {
		setStage(WHC_ERROR);
	} else if (!Protocol::processTokenResponse(msg, &boot.nonce)) {
		setStage(WHC_ERROR);
	} else {
		WH_LOG_DEBUG("Session key received");
		setStage(WHC_AUTHORIZE);
		initAuthorization();
	}
}

Message* Agent::createRegistrationRequest(bool sign) {
	try {
		auto msg = Protocol::createRegisterRequest( { getUid(), 0 },
				&boot.nonce, nullptr);
		if (msg) {
			if (sign && !msg->sign(getPKI())) {
				Message::recycle(msg);
				throw Exception(EX_SECURITY);
			}
			return msg;
		} else {
			throw Exception(EX_MEMORY);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Agent::processRegistrationResponse(Message *msg) noexcept {
	auto origin = msg->getOrigin();
	auto status = msg->getStatus();
	if (ctx.passkey && isStage(WHC_AUTHENTICATE) && boot.auth
			&& origin == boot.auth->getUid() && status == WH_AQLF_ACCEPTED) {
		WH_LOG_DEBUG("Resolution succeeded");
		setStage(WHC_BOOTSTRAP);
	} else if (!isStage(WHC_AUTHORIZE)) {
		setStage(WHC_ERROR);
	} else if (!boot.node || (ctx.passwordLength && !boot.auth)
			|| status == WH_AQLF_REJECTED) {
		setStage(WHC_ERROR);
	} else if (origin == boot.node->getUid() && status == WH_AQLF_ACCEPTED) {
		if (move(boot.node->getUid(), 0, true)) {
			WH_LOG_INFO("Registration succeeded");
			setStage(WHC_REGISTERED);
		} else {
			setStage(WHC_ERROR);
		}
	} else if (boot.auth && origin == boot.auth->getUid()
			&& status == WH_AQLF_REQUEST) {
		msg->setDestination(boot.node->getUid());
	} else {
		setStage(WHC_ERROR);
	}
}

void Agent::setStage(int stage) noexcept {
	if (stage != boot.stage) {
		boot.timer.now();
		boot.count = 0;
		boot.stage = stage;
		boot.connected = (stage == WHC_REGISTERED);

		if (stage == WHC_IDENTIFY || stage == WHC_BOOTSTRAP) {
			clearIdentifiers();
		} else if (stage == WHC_ERROR) {
			disable(boot.auth);
			disable(boot.node);
		} else if (stage == WHC_REGISTERED) {
			disable(boot.auth);
		} else {
			return;
		}
	}
}

int Agent::getStage() const noexcept {
	return boot.stage;
}

bool Agent::isStage(int stage) const noexcept {
	return (boot.stage == stage);
}

bool Agent::isExternalAuthEnabled() const noexcept {
	return (ctx.passkey || ctx.passwordLength);
}

void Agent::loadIdentifiers(bool auth) {
	try {
		if (boot.ids.getStatus()) {
			throw Exception(EX_STATE);
		}

		boot.ids.setStatus(1);
		boot.ids.clear();
		unsigned long long buffer[128];
		//-----------------------------------------------------------------
		auto n = Identity::getIdentifiers("BOOTSTRAP",
				(auth ? "auths" : "nodes"), buffer, ArraySize(buffer));
		if (!n) {
			n = Identity::getIdentifiers(buffer, ArraySize(buffer),
					(auth ? Hosts::AUTHENTICATOR : Hosts::BOOTSTRAP));
		}
		//-----------------------------------------------------------------
		if (n && (n = boot.ids.put(buffer, n))) {
			boot.ids.rewind();
			return;
		} else {
			throw Exception(EX_RESOURCE);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		clearIdentifiers();
		setStage(WHC_ERROR);
		throw;
	}
}

void Agent::clearIdentifiers() noexcept {
	boot.ids.setIndex(0);
	boot.ids.setLimit(0);
	boot.ids.setStatus(0);
	boot.root = 0;
}

void Agent::clear() noexcept {
	ctx = { };
	clearIdentifiers();
	boot.auth = nullptr;
	boot.node = nullptr;
	memset(&boot.nonce, 0, sizeof(boot.nonce));
	boot.count = 0;
	boot.stage = WHC_IDENTIFY;
	boot.connected = false;
}

} /* namespace wanhive */
