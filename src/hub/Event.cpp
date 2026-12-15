/*
 * Event.cpp
 *
 * Events counter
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

#include "Event.h"
#include "Hub.h"
#include "../base/unix/SystemException.h"
#include <sys/eventfd.h>

namespace wanhive {

Event::Event(bool semaphore, bool blocking) {
	auto flags = (semaphore ? EFD_SEMAPHORE : 0)
			| (blocking ? 0 : EFD_NONBLOCK);
	auto fd = eventfd(0, flags);
	if (fd != -1) {
		Descriptor::set(fd);
	} else {
		throw SystemException();
	}
}

Event::~Event() {

}

void Event::start() {

}

void Event::stop() noexcept {

}

bool Event::callback(void *arg) noexcept {
	if (getReference() != nullptr) {
		Handler<Event> *h = static_cast<Hub*>(getReference());
		return h->handle(this);
	} else {
		return false;
	}
}

bool Event::publish(void *arg) noexcept {
	return false;
}

ssize_t Event::read(unsigned long long &count) {
	count = 0; //Reset the count
	uint64_t eventCount;
	auto nRead = Descriptor::read(&eventCount, sizeof(eventCount));
	if (nRead == sizeof(eventCount)) {
		count = eventCount;
		return nRead;
	} else if (nRead == 0 || nRead == -1) {
		return nRead;
	} else {
		//Something broke
		throw Exception(EX_STATE);
	}
}

ssize_t Event::write(unsigned long long count) {
	uint64_t eventCount = count;
	return Descriptor::write(&eventCount, sizeof(eventCount));
}

} /* namespace wanhive */
