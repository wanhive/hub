/*
 * Logic.cpp
 *
 * Digital logic watcher
 *
 *
 * Copyright (C) 2022 Amit Kumar (amitkriit@gmail.com)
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

#include "Logic.h"
#include "Hub.h"

namespace wanhive {

Logic::Logic() noexcept {

}

Logic::~Logic() {

}

void Logic::start() {

}

void Logic::stop() noexcept {

}

bool Logic::callback(void *arg) noexcept {
	if (getReference() != nullptr) {
		Handler<Logic> *h = static_cast<Hub*>(getReference());
		return h->handle(this);
	} else {
		return false;
	}
}

bool Logic::publish(void *arg) noexcept {
	return false;
}

ssize_t Logic::report(LogicEvent &event) {
	return -1;
}

} /* namespace wanhive */
