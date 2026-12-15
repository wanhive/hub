/*
 * Beacon.cpp
 *
 * Beacon Hub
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

#include "Beacon.h"
#include "../base/common/Logger.h"
#include "../base/ds/Twiddler.h"

namespace wanhive {

Beacon::Beacon(unsigned long long uid, const char *path) noexcept :
		Gadget { uid, path } {
	clear();
}

Beacon::~Beacon() {

}

unsigned int Beacon::channel() const noexcept {
	return ctx.channel;
}

void Beacon::configure(void *arg) {
	try {
		Gadget::configure(arg);
		ctx.channel = getOptions().getNumber("EDGE", "channel");
		ctx.channel = (ctx.channel > Topic::MAX_ID) ? 0 : ctx.channel;
		WH_LOG_DEBUG("\nCHANNEL=%u\n", ctx.channel);
		setup();
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	} catch (...) {
		WH_LOG_EXCEPTION_U();
		throw Exception(EX_OPERATION);
	}
}

void Beacon::restore() noexcept {
	clear();
	Gadget::restore();
}

void Beacon::onAlarm(unsigned long long uid, unsigned long long ticks) noexcept {
	if (Gadget::share()) {
		transmit();
	}
}

bool Beacon::answer(Message *message) noexcept {
	return Edge::join(message, Agent::cycle());
}

bool Beacon::transmit() noexcept {
	auto message = Message::create();
	if (!message) {
		return false;
	}

	MessageHeader header;
	prepare(header, ctx.channel);
	message->putHeader(header);
	message->appendDouble(Agent::timestamp());
	message->setDestination(0);
	if (forward(message)) {
		return true;
	} else {
		Message::recycle(message);
		return false;
	}
}

void Beacon::setup() {

}

void Beacon::clear() noexcept {
	ctx.channel = 0;
}

} /* namespace wanhive */
