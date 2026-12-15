/*
 * Monitor.cpp
 *
 * Monitor Hub
 *
 *
 * Copyright (C) 2026 Wanhive Systems Private Limited (info@wanhive.com)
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

#include "Monitor.h"
#include "../base/common/Logger.h"
#include "../util/commands.h"
#include <climits>

namespace wanhive {

Monitor::Monitor(unsigned long long uid, const char *path) noexcept :
		Agent { uid, path } {
	clear();
}

Monitor::~Monitor() {

}

bool Monitor::ping(unsigned int interval, unsigned int sqn,
		unsigned int tokens) noexcept {
	constexpr auto MAX = UINT_MAX;
	if (edge.latency) {
		auto estimate = ((interval * 5ULL) / (4ULL * edge.latency)) + 2ULL;
		tokens = (estimate > MAX) ? (MAX) : static_cast<unsigned int>(estimate);
	}

	return call(edge.id, sqn, tokens);
}

bool Monitor::call(unsigned long long id, unsigned int sqn,
		unsigned int tokens) noexcept {
	if (id == getUid()) {
		return false;
	}

	auto message = Message::create();
	if (message) {
		edge.sqn = sqn;
		edge.latency = (edge.id == id) ? edge.latency : 0;
		edge.id = id;
		MessageHeader header;
		header.setAddress(0, id);
		header.setControl(Message::HLEN, edge.sqn, 0);
		header.setContext(0, 0, WH_AQLF_REQUEST);
		message->putHeader(header);
		message->appendData32(tokens);
		message->setDestination(0);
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

bool Monitor::join(const Message *message) noexcept {
	if (!((message) && (message->getSession() == 0)
			&& message->checkContext(0, 0, WH_AQLF_ACCEPTED)
			&& message->getPayloadLength() == sizeof(uint32_t))) {
		return false;
	}

	auto id = message->getSource();
	auto sqn = message->getSequenceNumber();
	auto latency = message->getData32(0);
	if ((id != getUid()) && (id == edge.id) && (sqn == edge.sqn)) {
		edge.latency = latency;
		return true;
	} else {
		return false;
	}
}

bool Monitor::target(unsigned long long id, unsigned int latency) noexcept {
	if (id != getUid()) {
		edge = { id, latency, 0 };
		return true;
	} else {
		end();
		return false;
	}
}

unsigned long long Monitor::target() const noexcept {
	return edge.id;
}

unsigned int Monitor::latency() const noexcept {
	return edge.latency;
}

void Monitor::end() noexcept {
	edge = { getUid(), 0, 0 };
}

void Monitor::configure(void *arg) {
	try {
		Agent::configure(arg);
		WH_LOG_DEBUG("Setting things up...");
		setup();
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	} catch (...) {
		WH_LOG_EXCEPTION_U();
		throw Exception(EX_OPERATION);
	}
}

void Monitor::restore() noexcept {
	clear();
	Agent::restore();
}

void Monitor::setup() {

}

void Monitor::clear() noexcept {
	end();
}

} /* namespace wanhive */
