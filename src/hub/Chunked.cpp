/*
 * Chunked.cpp
 *
 * Chunk operations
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

#include "Chunked.h"
#include "Slot.h"
#include "../util/Hash.h"
#include <openssl/crypto.h>
#include <type_traits>

namespace {

struct ChunkState {
	unsigned long long context { };
	uint16_t limit { };
	uint16_t received { };
	uint16_t flags { };
	uint16_t prefixLength { };
	unsigned char prefix[2 * wanhive::Hash::SIZE] { };
};

static_assert(std::is_trivially_destructible_v<ChunkState>);

}  // namespace

namespace wanhive {

void Chunked::reset(Watcher *watcher) noexcept {
	if (watcher) {
		if (auto buf = watcher->staging(); buf != nullptr) {
			OPENSSL_cleanse(buf->array(), buf->capacity());
			buf->clear();
		}

		if (auto scr = watcher->scratch(); (scr.base && scr.length)) {
			Slot::free<ChunkState>(scr);
			OPENSSL_cleanse(scr.base, scr.length);
		}
	}
}

bool Chunked::send(Watcher *watcher, const MessageHeader &header, Data blob,
		Data prefix) noexcept {
	if (!watcher || !watcher->staging() || !blob.base || !blob.length
			|| blob.length > Staging::CAPACITY
			|| (prefix.length && !prefix.base)) {
		return false;
	}

	const auto count = Chunk::packets(Message::MPS,
			static_cast<unsigned int>(blob.length),
			static_cast<unsigned int>(prefix.length));
	if (!count || !Message::available(count)) {
		return false;
	}

	constexpr unsigned int STEP = Message::MPS - Chunk::HLEN;
	const auto limit = static_cast<uint16_t>(blob.length);
	unsigned int offset = 0;
	unsigned int frame = 0;
	Chunk chunk;

	while (offset < blob.length) {
		const unsigned int pfxLen =
				(frame == 0) ? static_cast<unsigned int>(prefix.length) : 0;
		const unsigned int cap = STEP - pfxLen;
		const auto len = Twiddler::min(cap,
				static_cast<unsigned int>(blob.length - offset));
		const bool isLast = ((offset + len) == blob.length);

		chunk.header().set(limit, static_cast<uint16_t>(offset),
				static_cast<uint16_t>(len), isLast ? 1 : 0);
		chunk.setData(blob.base + offset);
		if (!chunk.valid()) {
			return false;
		}

		auto msg = Message::create();
		if (!msg) {
			return false;
		}

		msg->header() = header;
		msg->header().setLength(Message::HLEN);
		if (!msg->packHeader()
				|| (pfxLen && !msg->appendBytes(prefix.base, pfxLen))
				|| !msg->appendChunk(chunk) || !watcher->publish(msg)) {
			Message::recycle(msg);
			return false;
		}

		offset += len;
		++frame;
	}
	return true;
}

int Chunked::receive(Watcher *watcher, const Message *message,
		unsigned long long context, unsigned int prefixLength,
		Data &assembled) noexcept {
	Data unused { };
	return receive(watcher, message, context, prefixLength, assembled, unused);
}

int Chunked::receive(Watcher *watcher, const Message *message,
		unsigned long long context, unsigned int prefixLength, Data &assembled,
		Data &prefix) noexcept {
	if (!watcher || !watcher->staging() || !message
			|| prefixLength > (2 * Hash::SIZE)) {
		reset(watcher);
		return -1;
	}

	auto scr = watcher->scratch();
	auto state = Slot::get<ChunkState>(scr);
	if (!state) {
		reset(watcher);
		return -1;
	}

	auto staging = watcher->staging();
	const bool isFirst = (state->limit == 0);
	const unsigned int chunkIndex = isFirst ? prefixLength : 0;

	Chunk chunk;
	if (!message->getChunk(chunkIndex, chunk) || !chunk.valid()) {
		reset(watcher);
		return -1;
	}

	const auto &chdr = chunk.header();
	if (!chdr.getLimit() || !chdr.getLength()
			|| chdr.getLimit() > staging->capacity()
			|| message->getPayloadLength() != (chunkIndex + chunk.size())) {
		reset(watcher);
		return -1;
	}

	const bool isLast = ((chdr.getOffset() + chdr.getLength())
			== chdr.getLimit());
	if ((isLast && chdr.getFlags() != 1) || (!isLast && chdr.getFlags() != 0)) {
		reset(watcher);
		return -1;
	}

	if (chdr.getOffset() == 0) {
		reset(watcher);
		state = Slot::create<ChunkState>(scr);
		if (!state || !staging->setLimit(chdr.getLimit())) {
			reset(watcher);
			return -1;
		}
		state->context = context;
		state->limit = chdr.getLimit();
		state->received = 0;
		state->flags = chdr.getFlags();
		state->prefixLength = static_cast<uint16_t>(prefixLength);
		if (prefixLength
				&& !message->getBytes(0, state->prefix, prefixLength)) {
			reset(watcher);
			return -1;
		}
	} else if (isFirst || state->limit != chdr.getLimit()
			|| state->received != chdr.getOffset() || state->context != context
			|| state->prefixLength != prefixLength) {
		reset(watcher);
		return -1;
	}

	if (staging->put(chunk.getData(), chdr.getLength()) != chdr.getLength()) {
		reset(watcher);
		return -1;
	}

	state->received = static_cast<uint16_t>(state->received + chdr.getLength());
	state->flags = chdr.getFlags();

	if (staging->isFull()) {
		assembled = { staging->array(), state->received };
		prefix = { state->prefixLength ? state->prefix : nullptr,
				state->prefixLength };
		return 1;
	}
	return 0;
}

} /* namespace wanhive */
