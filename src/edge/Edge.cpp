/*
 * Edge.cpp
 *
 * Edge Hub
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

#include "Edge.h"
#include "../base/common/Logger.h"
#include "../base/unix/Time.h"
#include "../util/commands.h"

namespace wanhive {

Edge::Edge(unsigned long long uid, const char *path) noexcept :
		Agent { uid, path } {
	clear();

}

Edge::~Edge() {

}

void Edge::join(bool enable) noexcept {
	ctx.join = enable;
	if (!enable) {
		end();
	}
}

bool Edge::join() const noexcept {
	return ctx.join;
}

bool Edge::join(Message *message, unsigned int interval) noexcept {
	auto success = (message) && (message->getSession() == 0)
			&& message->checkContext(0, 0, WH_AQLF_REQUEST)
			&& (message->getPayloadLength() == sizeof(uint32_t))
			&& join(message->getSource(), message->getData32(0));
	if (success) {
		WH_LOG_DEBUG("Node %llu requested %u tokens", meta.id, meta.tokens);
		message->setData32(0, interval);
		message->putLength(Message::HLEN + sizeof(uint32_t));
		message->writeDestination(meta.id);
		message->setDestination(0);
		message->putStatus(WH_AQLF_ACCEPTED);
		return true;
	} else {
		return false;
	}
}

bool Edge::join(unsigned long long id, unsigned int tokens) noexcept {
	if (join() && (id != getUid())) {
		meta = { id, tokens };
		return true;
	} else {
		end();
		return false;
	}
}

void Edge::end() noexcept {
	meta = { getUid(), 0 };
}

bool Edge::access() noexcept {
	if (joined()) {
		meta.tokens -= 1;
		return true;
	} else {
		end();
		return false;
	}
}

bool Edge::joined() const noexcept {
	return ((meta.id != getUid()) && (meta.tokens != 0));
}

unsigned long long Edge::peer() const noexcept {
	return meta.id;
}

void Edge::configure(void *arg) {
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

void Edge::restore() noexcept {
	clear();
	Agent::restore();
}

void Edge::setup() {

}

void Edge::clear() noexcept {
	join(false);
}

} /* namespace wanhive */
