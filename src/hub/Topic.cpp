/*
 * Topic.cpp
 *
 * Topic subscriptions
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

#include "Topic.h"
#include "../base/ds/Twiddler.h"

namespace wanhive {

Topic::Topic() noexcept {

}

Topic::~Topic() {

}

bool Topic::set(unsigned int id) noexcept {
	auto valid = (id < COUNT);
	if (valid && !Twiddler::test(bits, id)) {
		Twiddler::set(bits, id);
		_count += 1;
		return true;
	} else {
		return valid;
	}
}

void Topic::clear(unsigned int id) noexcept {
	if (id < COUNT && _count && Twiddler::test(bits, id)) {
		Twiddler::clear(bits, id);
		_count -= 1;
	}
}

bool Topic::test(unsigned int id) const noexcept {
	if (id < COUNT && _count) {
		return Twiddler::test(bits, id);
	} else {
		return false;
	}
}

unsigned int Topic::count() const noexcept {
	return _count;
}

} /* namespace wanhive */
