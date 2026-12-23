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

} /* namespace wanhive */
