/*
 * Tokens.cpp
 *
 * Token Bucket
 *
 *
 * Copyright (C) 2024 Amit Kumar (amitkriit@gmail.com)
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

#include "Tokens.h"
#include <climits>

namespace {

constexpr unsigned long long TB_LIMIT = UINT_MAX;

}  // namespace

namespace wanhive {

Tokens::Tokens() noexcept :
		Counter { TB_LIMIT }, active { false } {

}

Tokens::Tokens(unsigned int count) noexcept :
		Counter { TB_LIMIT }, active { true } {
	Counter::setCount(count);
}

Tokens::~Tokens() {

}

void Tokens::fill(unsigned int count) noexcept {
	Counter::setCount(count);
	active = true;
}

unsigned int Tokens::drain() noexcept {
	auto result = Counter::getCount();
	Counter::setCount(0);
	return static_cast<unsigned int>(result);
}

bool Tokens::take(unsigned int count) noexcept {
	return !active || Counter::down(count);
}

bool Tokens::add(unsigned int count) noexcept {
	if (Counter::up(count)) {
		active = true;
		return true;
	} else {
		return false;
	}
}

unsigned int Tokens::available() const noexcept {
	return static_cast<unsigned int>(Counter::getCount());
}

} /* namespace wanhive */
