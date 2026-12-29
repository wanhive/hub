/*
 * @file Chunk.h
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

#ifndef WH_UTIL_CHUNK_H_
#define WH_UTIL_CHUNK_H_
#include "ChunkHeader.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Chunk of data
 */
class Chunk {
public:
	/**
	 * Default constructor: performs zero-initialization.
	 */
	Chunk() noexcept;
	/**
	 * Destructor
	 */
	~Chunk();
	//-----------------------------------------------------------------
	/**
	 * Clears the header and resets the data pointer.
	 */
	void clear() noexcept;
	/**
	 * Validates the chunk.
	 * @return true if a valid chunk, false otherwise
	 */
	bool valid() const noexcept;
	/**
	 * Returns the minimum buffer capacity for storing the serialized chunk.
	 * @return serialized chunk's size in bytes, zero on error (invalid chunk)
	 */
	unsigned int size() const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Sets the pointer to the data buffer.
	 * @param buffer's pointer
	 */
	void setData(const unsigned char *data) noexcept;
	/**
	 * Returns the pointer to the data buffer.
	 * @return buffer's pointer
	 */
	const unsigned char* getData() const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Provides direct access to the header.
	 * @return header's reference
	 */
	auto& header() noexcept {
		return _header;
	}
	/**
	 * Provides direct read-only access to the header.
	 * @return header's reference
	 */
	const auto& header() const noexcept {
		return _header;
	}
	//-----------------------------------------------------------------
	/**
	 * Calculates the number of packets required to carry chunks of data.
	 * @param mps maximum payload size of a packet in bytes
	 * @param total total data size in bytes
	 * @return packet count, 0 on error
	 */
	static unsigned int packets(unsigned int mps, unsigned int total) noexcept;
	/**
	 * Calculates the number of packets required to carry chunks of data.
	 * @param mps maximum payload size of a packet in bytes
	 * @param total total data size in bytes
	 * @param prefix size of extra data before the first chunk in bytes
	 * @return packet count, 0 on error
	 */
	static unsigned int packets(unsigned int mps, unsigned int total,
			unsigned int prefix) noexcept;
public:
	/*! Serialized header's size in bytes */
	static constexpr unsigned int HLEN = ChunkHeader::SIZE;
private:
	ChunkHeader _header;
	const unsigned char *_data { };
};

} /* namespace wanhive */

#endif /* WH_UTIL_CHUNK_H_ */
