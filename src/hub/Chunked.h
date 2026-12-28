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
	 * Cleanses Watcher's staging buffer and resets chunk tracking state in
	 * watcher's scratch buffer.
	 * @param watcher target watcher (can be nullptr)
	 */
	static void reset(Watcher *watcher) noexcept;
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
	/**
	 * Accumulates chunks of data into Watcher's staging buffer and tracks
	 * the sequence state.
	 * @param watcher source watcher
	 * @param message incoming chunk message
	 * @param context expected binding value
	 * @param prefixLength byte count preceding the chunk on the first frame
	 * @param assembled receives the assembled chunk view when return value is 1
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	static int receive(Watcher *watcher, const Message *messsage,
			unsigned long long context, unsigned int prefixLength,
			Data &assembled) noexcept;
	/**
	 * Accumulates chunks of data into Watcher's staging buffer, and tracks
	 * the sequence state and the prefix.
	 * @param watcher source watcher
	 * @param message incoming chunk message
	 * @param context expected binding value
	 * @param prefixLength byte count preceding the chunk on the first frame
	 * @param assembled receives the assembled chunk view when return value is 1
	 * @param prefix receives frame 0's captured prefix view when return value is 1
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	static int receive(Watcher *watcher, const Message *message,
			unsigned long long context, unsigned int prefixLength,
			Data &assembled, Data &prefix) noexcept;
};

} /* namespace wanhive */

#endif /* WH_HUB_CHUNKED_H_ */
