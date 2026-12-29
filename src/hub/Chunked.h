/**
 * @file Chunked.h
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

#ifndef WH_HUB_CHUNKED_H_
#define WH_HUB_CHUNKED_H_
#include "../reactor/Watcher.h"
#include "../util/Message.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Chunk Operations
 * @details Assembles and disassembles chunks of data.
 */
class Chunked {
public:
	/**
	 * Resets Watcher's staging buffer and scratch buffer for the next cycle.
	 * @param watcher target watcher (can be nullptr)
	 */
	static void reset(Watcher *watcher) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Splits a binary artifact into message frames (with an optional prefix
	 * placed before the first chunk) and publishes them to a watcher.
	 * @param w target watcher
	 * @param header message header
	 * @param blob binary data to transmit
	 * @param prefix optional header/token bytes placed before frame 0's chunk
	 * @return true on success, false on error
	 */
	static bool send(Watcher *w, const MessageHeader &header, Data blob,
			Data prefix = { }) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Accumulates chunks of data into Watcher's staging buffer and tracks
	 * the sequence state.
	 * @param watcher source watcher
	 * @param message incoming chunk message
	 * @param assembled receives the assembled chunk view
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	static int receive(Watcher *watcher, const Message *message,
			Data &assembled) noexcept;
	/**
	 * Accumulates chunks of data into Watcher's staging buffer, and tracks
	 * the sequence state and the prefix.
	 * @param watcher source watcher
	 * @param message incoming chunk message
	 * @param assembled receives the assembled chunk view
	 * @param prefix provides the expected prefix length in bytes and receives
	 * the first frame's captured prefix view
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	static int receive(Watcher *watcher, const Message *message,
			Data &assembled, Data &prefix) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Accumulates chunks of data into Watcher's staging buffer and tracks
	 * the sequence state.
	 * @param watcher source watcher
	 * @param message incoming chunk message
	 * @param assembled stores the assembled chunk
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	static int receive(Watcher *watcher, const Message *message,
			Cache &assembled) noexcept;
	/**
	 * Accumulates chunks of data into Watcher's staging buffer, and tracks
	 * the sequence state and the prefix.
	 * @param watcher source watcher
	 * @param message incoming chunk message
	 * @param assembled stores the assembled chunk view
	 * @param prefix provides the expected prefix length in bytes and stores
	 * the first frame's captured prefix
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	static int receive(Watcher *watcher, const Message *message,
			Cache &assembled, Cache &prefix) noexcept;
};

} /* namespace wanhive */

#endif /* WH_HUB_CHUNKED_H_ */
