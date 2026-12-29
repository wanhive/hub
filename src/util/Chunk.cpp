/*
 * Chunk.cpp
 *
 * Chunk of data
 *
 *
 * Copyright (C) 2026 Amit Kumar (amitkriit@gmail.com)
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

#include "Chunk.h"
#include "../base/ds/Twiddler.h"

namespace wanhive {

Chunk::Chunk() noexcept {

}

Chunk::~Chunk() {

}

void Chunk::clear() noexcept {
	_header.clear();
	_data = nullptr;
}

bool Chunk::valid() const noexcept {
	return _header.valid() && (_data || !_header.getLength());
}

unsigned int Chunk::size() const noexcept {
	if (valid()) {
		return (_header.getLength() + HLEN);
	} else {
		return 0;
	}
}

void Chunk::setData(const unsigned char *data) noexcept {
	_data = data;
}

const unsigned char* Chunk::getData() const noexcept {
	return _data;
}

unsigned int Chunk::packets(unsigned int mps, unsigned int total) noexcept {
	if ((total != 0) && (total <= UINT16_MAX) && (mps > Chunk::HLEN)) {
		const auto step = mps - Chunk::HLEN;
		return (1 + ((total - 1) / step));
	} else {
		return 0;
	}
}

unsigned int Chunk::packets(unsigned int mps, unsigned int total,
		unsigned int prefix) noexcept {
	if (!total || total > UINT16_MAX || mps <= Chunk::HLEN) {
		return 0;
	}

	const auto step = mps - Chunk::HLEN;
	if (prefix > step) {
		return 0;
	}

	const auto first = step - prefix;
	if (total <= first) {
		return 1;
	}
	const auto remaining = total - first;
	return 2 + ((remaining - 1) / step);
}

} /* namespace wanhive */
