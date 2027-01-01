/*
 * Chunker.cpp
 *
 * Chunk generator
 *
 *
 * Copyright (C) 2027 Amit Kumar (amitkriit@gmail.com)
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

#include "Chunker.h"
#include "../util/Hash.h"

namespace wanhive {

Chunker::Chunker(unsigned int capacity) noexcept :
		capacity { capacity } {

}

Chunker::~Chunker() {

}

bool Chunker::setup(MessageHeader header, Data blob, Data prefix) noexcept {
	reset();

	if (!blob.base || !blob.length || blob.length > capacity
			|| (prefix.length && !prefix.base)
			|| (prefix.length > (2 * Hash::SIZE))) {
		return false;
	}

	const auto count = Chunk::packets(Message::MPS,
			static_cast<unsigned int>(blob.length),
			static_cast<unsigned int>(prefix.length));
	if (!count) {
		return false;
	}

	this->header = header;
	this->blob = blob;
	this->prefix = prefix;
	return true;
}

void Chunker::reset() noexcept {
	header = MessageHeader { };
	blob = Data { };
	prefix = Data { };
	offset = 0;
	frame = 0;
}

int Chunker::next(Message *message) noexcept {
	if (!message || !blob.base || !blob.length || offset >= blob.length) {
		reset();
		return -1;
	}

	constexpr unsigned int STEP = Message::MPS - Chunk::HLEN;
	const auto limit = static_cast<uint16_t>(blob.length);
	const unsigned int pfxLen =
			(frame == 0) ? static_cast<unsigned int>(prefix.length) : 0;
	const unsigned int cap = STEP - pfxLen;
	const auto len = Twiddler::min(cap,
			static_cast<unsigned int>(blob.length - offset));
	const bool isLast = ((offset + len) == blob.length);

	Chunk chunk;
	chunk.header().set(limit, static_cast<uint16_t>(offset),
			static_cast<uint16_t>(len), isLast ? 1 : 0);
	chunk.setData(blob.base + offset);
	if (!chunk.valid()) {
		reset();
		return -1;
	}

	message->header() = header;
	message->header().setLength(Message::HLEN);
	if (!message->packHeader()
			|| (pfxLen && !message->appendBytes(prefix.base, pfxLen))
			|| !message->appendChunk(chunk)) {
		reset();
		return -1;
	}

	offset += len;
	++frame;

	if (isLast) {
		reset();
		return 1;
	}
	return 0;
}

} /* namespace wanhive */
