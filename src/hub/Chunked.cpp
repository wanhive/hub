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
#include <cstring>
#include <type_traits>

namespace {

struct ChunkState {
	unsigned int received { };
	struct {
		unsigned int length { };
		unsigned char data[2 * wanhive::Hash::SIZE] { };
	} prefix;
	struct {
		unsigned char header[wanhive::Message::HLEN] { };
	} message;
	struct {
		unsigned char header[wanhive::Chunk::HLEN] { };
	} chunk;
};

wanhive::MessageHeader getMessageContext(const ChunkState &state) noexcept {
	return wanhive::MessageHeader { state.message.header };
}

void setMessageContext(ChunkState &state,
		const wanhive::MessageHeader &header) noexcept {
	header.write(state.message.header);
}

wanhive::ChunkHeader getChunkContext(const ChunkState &state) noexcept {
	return wanhive::ChunkHeader { state.chunk.header };
}

void setChunkContext(ChunkState &state,
		const wanhive::ChunkHeader &header) noexcept {
	header.write(state.chunk.header);
}

bool checkContext(const ChunkState &state, const wanhive::MessageHeader &mh,
		const wanhive::ChunkHeader &ch) noexcept {
	const auto rmh = getMessageContext(state);
	const auto rch = getChunkContext(state);
	return rmh.address().equals(mh.address())
			&& rmh.control().equals(mh.getSession())
			&& (rmh.context().equals(mh.context()))
			&& (rch.getLimit() == ch.getLimit());
}

static_assert(std::is_trivially_destructible_v<ChunkState>);

}  // namespace

namespace wanhive {

void Chunked::reset(Watcher *watcher) noexcept {
	if (watcher) {
		if (auto staging = watcher->staging(); staging != nullptr) {
			staging->setIndex(0);
			staging->setLimit(0);
		}

		if (auto scr = watcher->scratch(); (scr.base && scr.length)) {
			Slot::free<ChunkState>(scr);
			memset(scr.base, 0, scr.length);
		}
	}
}

bool Chunked::send(Watcher *watcher, const MessageHeader &header, Data blob,
		Data prefix) noexcept {
	if (!watcher || !watcher->staging() || !blob.base || !blob.length
			|| blob.length > Staging::CAPACITY
			|| (prefix.length && !prefix.base)
			|| (prefix.length > (2 * Hash::SIZE))) {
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
		Data &assembled) noexcept {
	Data unused { };
	return receive(watcher, message, assembled, unused);
}

int Chunked::receive(Watcher *watcher, const Message *message, Data &assembled,
		Data &prefix) noexcept {
	if (!watcher || !watcher->staging() || !message
			|| prefix.length > (2 * Hash::SIZE)) {
		reset(watcher);
		return -1;
	}

	auto state = Slot::get<ChunkState>(watcher->scratch());
	if (!state) {
		reset(watcher);
		return -1;
	}

	auto staging = watcher->staging();
	const bool isFirst = (staging->getLimit() == 0);
	const unsigned int chunkIndex = isFirst ? prefix.length : 0;

	Chunk chunk;
	if (!message->getChunk(chunkIndex, chunk) || !chunk.valid()) {
		reset(watcher);
		return -1;
	}

	const auto &chdr = chunk.header();
	if ((isFirst && (state->received || chdr.getOffset())) || !chdr.getLimit()
			|| !chdr.getLength() || (chdr.getLimit() > staging->capacity())
			|| (message->getPayloadLength() != (chunkIndex + chunk.size()))) {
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
		state = Slot::create<ChunkState>(watcher->scratch());
		if (!state || !staging->setLimit(chdr.getLimit())) {
			reset(watcher);
			return -1;
		}

		if (prefix.length
				&& !message->getBytes(0, state->prefix.data, prefix.length)) {
			reset(watcher);
			return -1;
		}

		state->prefix.length = static_cast<unsigned int>(prefix.length);
		setMessageContext(*state, message->header());
		setChunkContext(*state, chdr);
	} else if (staging->getLimit() != chdr.getLimit()
			|| staging->getIndex() != chdr.getOffset()
			|| !checkContext(*state, message->header(), chdr)
			|| state->prefix.length != prefix.length) {
		reset(watcher);
		return -1;
	}

	if (staging->put(chunk.getData(), chdr.getLength()) != chdr.getLength()) {
		reset(watcher);
		return -1;
	}

	state->received += chdr.getLength();

	if (staging->isFull() && (staging->getIndex() == state->received)) {
		staging->rewind();
		assembled = { staging->array(), state->received };
		prefix = { state->prefix.length ? state->prefix.data : nullptr,
				state->prefix.length };
		return 1;
	}
	return 0;
}

int Chunked::receive(Watcher *watcher, const Message *message,
		Cache &assembled) noexcept {
	Cache unused { };
	return receive(watcher, message, assembled, unused);
}

int Chunked::receive(Watcher *watcher, const Message *message, Cache &assembled,
		Cache &prefix) noexcept {
	if (!watcher || !watcher->staging() || !message || !assembled.base
			|| !assembled.length || prefix.length > (2 * Hash::SIZE)
			|| (prefix.length && !prefix.base)) {
		reset(watcher);
		return -1;
	}

	auto state = Slot::get<ChunkState>(watcher->scratch());
	if (!state) {
		reset(watcher);
		return -1;
	}

	auto staging = watcher->staging();
	const bool isFirst = (staging->getLimit() == 0);
	const unsigned int chunkIndex = isFirst ? prefix.length : 0;

	Chunk chunk;
	if (!message->getChunk(chunkIndex, chunk) || !chunk.valid()) {
		reset(watcher);
		return -1;
	}

	const auto &chdr = chunk.header();
	if ((isFirst && (state->received || chdr.getOffset())) || !chdr.getLimit()
			|| !chdr.getLength() || (chdr.getLimit() > staging->capacity())
			|| (message->getPayloadLength() != (chunkIndex + chunk.size()))) {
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
		state = Slot::create<ChunkState>(watcher->scratch());
		if (!state || !staging->setLimit(chdr.getLimit())) {
			reset(watcher);
			return -1;
		}

		if (prefix.length
				&& !message->getBytes(0, state->prefix.data, prefix.length)) {
			reset(watcher);
			return -1;
		}

		state->prefix.length = static_cast<uint16_t>(prefix.length);
		setMessageContext(*state, message->header());
		setChunkContext(*state, chdr);
	} else if (staging->getLimit() != chdr.getLimit()
			|| staging->getIndex() != chdr.getOffset()
			|| !checkContext(*state, message->header(), chdr)
			|| state->prefix.length != prefix.length) {
		reset(watcher);
		return -1;
	}

	if (staging->put(chunk.getData(), chdr.getLength()) != chdr.getLength()) {
		reset(watcher);
		return -1;
	}

	state->received += chdr.getLength();

	if (staging->isFull() && (staging->getIndex() == state->received)) {
		if (assembled.length < state->received
				|| prefix.length < state->prefix.length) {
			reset(watcher);
			return -1;
		}

		::memcpy(assembled.base, staging->array(), state->received);
		assembled.length = state->received;

		if (state->prefix.length) {
			::memcpy(prefix.base, state->prefix.data, state->prefix.length);
		}
		prefix.length = state->prefix.length;

		reset(watcher);
		return 1;
	}
	return 0;
}

} /* namespace wanhive */
