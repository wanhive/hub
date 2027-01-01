/*
 * Assembler.cpp
 *
 * Chunk reassembler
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

#include "Assembler.h"
#include "Slot.h"
#include "../util/Hash.h"
#include <cstddef>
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
			&& rmh.context().equals(mh.context())
			&& (rch.getLimit() == ch.getLimit());
}

void reset(wanhive::Watcher *watcher) noexcept {
	if (watcher) {
		if (auto staging = watcher->staging(); staging != nullptr) {
			staging->setIndex(0);
			staging->setLimit(0);
		}

		if (auto scr = watcher->scratch(); (scr.base && scr.length)) {
			wanhive::Slot::free<ChunkState>(scr);
			::memset(scr.base, 0, scr.length);
		}
	}
}

int accumulate(wanhive::Watcher *watcher, const wanhive::Message *message,
		size_t expectedPrefix, ChunkState *&outState) noexcept {
	outState = nullptr;
	if (!watcher || !watcher->staging() || !message
			|| expectedPrefix > (2 * wanhive::Hash::SIZE)) {
		reset(watcher);
		return -1;
	}

	auto state = wanhive::Slot::get<ChunkState>(watcher->scratch());
	if (!state) {
		reset(watcher);
		return -1;
	}

	auto staging = watcher->staging();
	const bool isFirst = (staging->getLimit() == 0);
	const unsigned int chunkIndex =
			isFirst ? static_cast<unsigned int>(expectedPrefix) : 0;

	wanhive::Chunk chunk;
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
		state = wanhive::Slot::create<ChunkState>(watcher->scratch());
		if (!state || !staging->setLimit(chdr.getLimit())) {
			reset(watcher);
			return -1;
		}

		if (expectedPrefix
				&& !message->getBytes(0, state->prefix.data, expectedPrefix)) {
			reset(watcher);
			return -1;
		}

		state->prefix.length = static_cast<unsigned int>(expectedPrefix);
		setMessageContext(*state, message->header());
		setChunkContext(*state, chdr);
	} else if (staging->getLimit() != chdr.getLimit()
			|| staging->getIndex() != chdr.getOffset()
			|| !checkContext(*state, message->header(), chdr)
			|| state->prefix.length != expectedPrefix) {
		reset(watcher);
		return -1;
	}

	if (staging->put(chunk.getData(), chdr.getLength()) != chdr.getLength()) {
		reset(watcher);
		return -1;
	}

	state->received += chdr.getLength();

	if (staging->isFull() && (staging->getIndex() == state->received)) {
		outState = state;
		return 1;
	}
	return 0;
}

static_assert(std::is_trivially_destructible_v<ChunkState>);

}  // namespace

namespace wanhive {

Assembler::Assembler(Watcher *watcher) noexcept :
		watcher { watcher } {

}

Assembler::~Assembler() {

}

void Assembler::reset() noexcept {
	::reset(watcher);
}

int Assembler::next(const Message *message, Data &assembled) noexcept {
	Data unused { };
	return next(message, assembled, unused);
}

int Assembler::next(const Message *message, Data &assembled,
		Data &prefix) noexcept {
	ChunkState *state = nullptr;
	const int status = accumulate(watcher, message, prefix.length, state);
	if (status != 1) {
		return status;
	}

	auto staging = watcher->staging();
	staging->rewind();
	assembled = { staging->array(), state->received };
	prefix = { state->prefix.length ? state->prefix.data : nullptr,
			state->prefix.length };
	return 1;
}

int Assembler::next(const Message *message, Cache &assembled) noexcept {
	Cache unused { };
	return next(message, assembled, unused);
}

int Assembler::next(const Message *message, Cache &assembled,
		Cache &prefix) noexcept {
	if (!assembled.base || !assembled.length
			|| (prefix.length && !prefix.base)) {
		reset();
		return -1;
	}

	ChunkState *state = nullptr;
	const int status = accumulate(watcher, message, prefix.length, state);
	if (status != 1) {
		return status;
	}

	if (assembled.length < state->received
			|| prefix.length < state->prefix.length) {
		reset();
		return -1;
	}

	auto staging = watcher->staging();
	::memcpy(assembled.base, staging->array(), state->received);
	assembled.length = state->received;

	if (state->prefix.length) {
		::memcpy(prefix.base, state->prefix.data, state->prefix.length);
	}
	prefix.length = state->prefix.length;

	reset();
	return 1;
}

} /* namespace wanhive */
