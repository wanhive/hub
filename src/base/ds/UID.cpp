/*
 * UID.cpp
 *
 * Unique identifier
 *
 *
 * Copyright (C) 2021 Amit Kumar (amitkriit@gmail.com)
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

#include "UID.h"
#include "../common/Atomic.h"

namespace wanhive {

unsigned long long UID::_next = UID::MIN;

UID::UID() noexcept :
		uid(next()) {

}

UID::~UID() {

}

void UID::set(unsigned long long id) noexcept {
	this->uid = id;
}

unsigned long long UID::get() const noexcept {
	return uid;
}

unsigned long long UID::next() noexcept {
	return Atomic<unsigned long long>::fetchAndAdd(&_next, 1);
}

} /* namespace wanhive */
