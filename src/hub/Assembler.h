/**
 * @file Assembler.h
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

#ifndef WH_HUB_ASSEMBLER_H_
#define WH_HUB_ASSEMBLER_H_
#include "../reactor/Watcher.h"
#include "../util/Message.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Chunk reassembler
 * @details Accumulates incoming chunk frames into a Watcher's staging buffer.
 */
class Assembler {
public:
	/**
	 * Constructor: assigns the source watcher.
	 * @param watcher source watcher
	 */
	Assembler(Watcher *watcher) noexcept;
	/**
	 * Destructor
	 */
	~Assembler();
	/**
	 * Resets watcher's staging buffer and scratch buffer for the next cycle.
	 */
	void reset() noexcept;
	//-----------------------------------------------------------------
	/**
	 * Accumulates chunks of data into watcher's staging buffer and tracks
	 * the sequence state. The caller must explicitly reset watcher's state
	 * on completion.
	 * @param message incoming chunk message
	 * @param assembled receives the assembled chunk view
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	int next(const Message *message, Data &assembled) noexcept;
	/**
	 * Accumulates chunks of data into watcher's staging buffer, and tracks
	 * the sequence state and the prefix. The caller must explicitly reset
	 * watcher's state on completion.
	 * @param message incoming chunk message
	 * @param assembled receives the assembled chunk view
	 * @param prefix provides the expected prefix length in bytes and receives
	 * the first frame's captured prefix view
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	int next(const Message *message, Data &assembled, Data &prefix) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Accumulates chunks of data into watcher's staging buffer and tracks
	 * the sequence state.
	 * @param message incoming chunk message
	 * @param assembled stores the assembled chunk
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	int next(const Message *message, Cache &assembled) noexcept;
	/**
	 * Accumulates chunks of data into watcher's staging buffer, and tracks
	 * the sequence state and the prefix.
	 * @param message incoming chunk message
	 * @param assembled stores the assembled chunk
	 * @param prefix provides the expected prefix length in bytes and stores
	 * the first frame's captured prefix
	 * @return 1 when complete, 0 if more chunks are expected, -1 on error
	 */
	int next(const Message *message, Cache &assembled, Cache &prefix) noexcept;
private:
	Watcher *const watcher;
};

} /* namespace wanhive */

#endif /* WH_HUB_ASSEMBLER_H_ */
