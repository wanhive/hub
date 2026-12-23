/**
 * @file ChunkHeader.h
 *
 * Chunk Header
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

#ifndef WH_UTIL_CHUNKHEADER_H_
#define WH_UTIL_CHUNKHEADER_H_
#include <cstdint>

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Chunk Header
 * @details Compact 8-byte chunk header for prepending to the payload of
 * chunked messages.
 */
class ChunkHeader {
public:
	/**
	 * Default constructor: zeroes out the header data.
	 */
	ChunkHeader() noexcept;
	/**
	 * Constructor: populates the header data.
	 * @param limit total artifact size in bytes
	 * @param offset byte offset of a chunk
	 * @param length byte count of a chunk
	 * @param flags chunk's flags
	 */
	ChunkHeader(uint16_t limit, uint16_t offset, uint16_t length,
			uint16_t flags) noexcept;
	/**
	 * Constructor: populates the header data.
	 * @param data serialized header data
	 */
	ChunkHeader(const unsigned char *data) noexcept;
	/**
	 * Destructor
	 */
	~ChunkHeader();
	//-----------------------------------------------------------------
	/**
	 * Gets the total artifact size in bytes.
	 * @return limit in bytes
	 */
	uint16_t getLimit() const noexcept;
	/**
	 * Sets the total artifact size in bytes.
	 * @param limit limit in bytes
	 */
	void setLimit(uint16_t limit) noexcept;
	/**
	 * Gets the byte offset of a chunk.
	 * @return offset in bytes
	 */
	uint16_t getOffset() const noexcept;
	/**
	 * Sets the byte offset of a chunk.
	 * @param offset offset in bytes
	 */
	void setOffset(uint16_t offset) noexcept;
	/**
	 * Gets the byte count of a chunk.
	 * @return length in bytes
	 */
	uint16_t getLength() const noexcept;
	/**
	 * Sets the byte count of a chink.
	 * @param length length in bytes
	 */
	void setLength(uint16_t length) noexcept;
	/**
	 * Gets the header's flags.
	 * @return current flags
	 */
	uint16_t getFlags() const noexcept;
	/**
	 * Sets the header's flags.
	 * @param flags new flags
	 */
	void setFlags(uint16_t flags) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Gets the header data.
	 * @param limit stores the total artifact size in bytes
	 * @param offset stores the byte offset of a chunk
	 * @param length stores the chunk's length in bytes
	 * @param flags stores the header flags
	 */
	void get(uint16_t &limit, uint16_t &offset, uint16_t &length,
			uint16_t &flags) const noexcept;
	/**
	 * Sets the header data.
	 * @param limit total artifact size in bytes
	 * @param offset byte offset of a chunk
	 * @param length chunk's length in bytes
	 * @param flags header flags
	 */
	void set(uint16_t limit, uint16_t offset, uint16_t length,
			uint16_t flags) noexcept;
	/**
	 * Zeroes out the header data.
	 */
	void clear() noexcept;
	/**
	 * Checks whether the header data is valid.
	 * @return true if valid header, false otherwise
	 */
	bool valid() const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Reads the serialized header data.
	 * @param data serialized header data
	 */
	void read(const unsigned char *data) noexcept;
	/**
	 * Writes the header data.
	 * @param data output buffer
	 */
	void write(unsigned char *data) const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Reads the serialized header's limit field.
	 * @param data serialized header
	 * @return limit in bytes
	 */
	static uint16_t readLimit(const unsigned char *data) noexcept;
	/**
	 * Updates serialized header's limit field.
	 * @param data serialized header
	 * @param limit new limit in bytes
	 */
	static void writeLimit(unsigned char *data, uint16_t limit) noexcept;
	/**
	 * Reads the serialized header's offset field.
	 * @param data serialized header
	 * @return offset in bytes
	 */
	static uint16_t readOffset(const unsigned char *data) noexcept;
	/**
	 * Updates the serialized header's offset field.
	 * @param data serialized header
	 * @param offset new offset in bytes
	 */
	static void writeOffset(unsigned char *data, uint16_t offset) noexcept;
	/**
	 * Reads the serialized header's length field.
	 * @param data serialized header
	 * @return length in bytes
	 */
	static uint16_t readLength(const unsigned char *data) noexcept;
	/**
	 * Updates the serialized header's length field.
	 * @param data serialized header
	 * @param length new length in bytes
	 */
	static void writeLength(unsigned char *data, uint16_t length) noexcept;
	/**
	 * Reads the serialized header's flags field.
	 * @param data serialized header
	 * @return flags value
	 */
	static uint16_t readFlags(const unsigned char *data) noexcept;
	/**
	 * Updates the serialized header's flags field.
	 * @param data serialized header
	 * @param flags new flags
	 */
	static void writeFlags(unsigned char *data, uint16_t flags) noexcept;
public:
	/*! Serialized header's size in bytes */
	static constexpr unsigned int SIZE = 8;
private:
	struct {
		uint16_t limit;
		uint16_t offset;
		uint16_t length;
		uint16_t flags;
	} meta;
};

} /* namespace wanhive */

#endif /* WH_UTIL_CHUNKHEADER_H_ */
