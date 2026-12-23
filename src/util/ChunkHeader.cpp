/*
 * ChunkHeader.cpp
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

#include "ChunkHeader.h"
#include "../base/ds/Serializer.h"

namespace wanhive {

ChunkHeader::ChunkHeader() noexcept :
		meta { } {

}

ChunkHeader::ChunkHeader(uint16_t limit, uint16_t offset, uint16_t length,
		uint16_t flags) noexcept :
		meta { limit, offset, length, flags } {
}

ChunkHeader::ChunkHeader(const unsigned char *data) noexcept {
	read(data);
}

ChunkHeader::~ChunkHeader() {

}

uint16_t ChunkHeader::getLimit() const noexcept {
	return meta.limit;
}

void ChunkHeader::setLimit(uint16_t limit) noexcept {
	meta.limit = limit;
}

uint16_t ChunkHeader::getOffset() const noexcept {
	return meta.offset;
}

void ChunkHeader::setOffset(uint16_t offset) noexcept {
	meta.offset = offset;
}

uint16_t ChunkHeader::getLength() const noexcept {
	return meta.length;
}

void ChunkHeader::setLength(uint16_t length) noexcept {
	meta.length = length;
}

uint16_t ChunkHeader::getFlags() const noexcept {
	return meta.flags;
}

void ChunkHeader::setFlags(uint16_t flags) noexcept {
	meta.flags = flags;
}

void ChunkHeader::get(uint16_t &limit, uint16_t &offset, uint16_t &length,
		uint16_t &flags) const noexcept {
	limit = meta.limit;
	offset = meta.offset;
	length = meta.length;
	flags = meta.flags;
}

void ChunkHeader::set(uint16_t limit, uint16_t offset, uint16_t length,
		uint16_t flags) noexcept {
	meta = { limit, offset, length, flags };
}

void ChunkHeader::clear() noexcept {
	meta = { };
}

bool ChunkHeader::valid() const noexcept {
	return ((meta.offset <= meta.limit)
			&& (meta.length <= (meta.limit - meta.offset)));
}

void ChunkHeader::read(const unsigned char *data) noexcept {
	set(readLimit(data), readOffset(data), readLength(data), readFlags(data));
}

void ChunkHeader::write(unsigned char *data) const noexcept {
	writeLimit(data, getLimit());
	writeOffset(data, getOffset());
	writeLength(data, getLength());
	writeFlags(data, getFlags());
}

uint16_t ChunkHeader::readLimit(const unsigned char *data) noexcept {
	return Serializer::unpacku16(data);
}

void ChunkHeader::writeLimit(unsigned char *data, uint16_t limit) noexcept {
	Serializer::packi16(data, limit);
}

uint16_t ChunkHeader::readOffset(const unsigned char *data) noexcept {
	return Serializer::unpacku16(data + 2);
}

void ChunkHeader::writeOffset(unsigned char *data, uint16_t offset) noexcept {
	Serializer::packi16(data + 2, offset);
}

uint16_t ChunkHeader::readLength(const unsigned char *data) noexcept {
	return Serializer::unpacku16(data + 4);
}

void ChunkHeader::writeLength(unsigned char *data, uint16_t length) noexcept {
	Serializer::packi16(data + 4, length);
}

uint16_t ChunkHeader::readFlags(const unsigned char *data) noexcept {
	return Serializer::unpacku16(data + 6);
}

void ChunkHeader::writeFlags(unsigned char *data, uint16_t flags) noexcept {
	Serializer::packi16(data + 6, flags);
}

} /* namespace wanhive */
