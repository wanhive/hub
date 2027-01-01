/**
 * @file Chunker.h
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

#ifndef WH_HUB_CHUNKER_H_
#define WH_HUB_CHUNKER_H_
#include "../util/Message.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Stateful chunk generator
 * @details Splits a binary payload into sequential Message frames.
 */
class Chunker {
public:
	/**
	 * Constructor: sets the maximum binary payload size in bytes.
	 * @param capacity maximum payload size in bytes
	 */
	Chunker(unsigned int capacity) noexcept;
	/**
	 * Destructor
	 */
	~Chunker();
	//-----------------------------------------------------------------
	/**
	 * Initializes chunking state for a new payload transfer.
	 * @param header message header stored for every emitted frame
	 * @param blob binary payload view to split (must outlive the transfer)
	 * @param prefix optional prefix bytes placed before frame 0's chunk
	 * @return packet count on success, 0 if inputs are invalid
	 */
	unsigned int setup(MessageHeader header, Data blob,
			Data prefix = { }) noexcept;
	/**
	 * Clears stored header, views, offset, and frame counter.
	 */
	void reset() noexcept;
	//-----------------------------------------------------------------
	/**
	 * Writes the next chunk frame into the supplied Message.
	 * @param message target message receiving header, optional prefix, and chunk
	 * @return 1 when the final chunk is written, 0 if more chunks remain, -1 on error
	 */
	int next(Message *message) noexcept;
private:
	const unsigned int capacity;
	MessageHeader header { };
	Data blob { };
	Data prefix { };
	unsigned int offset { };
	unsigned int frame { };
};

} /* namespace wanhive */

#endif /* WH_HUB_CHUNKER_H_ */
