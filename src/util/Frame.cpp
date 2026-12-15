/*
 * Frame.cpp
 *
 * Message frame
 *
 *
 * Copyright (C) 2022 Amit Kumar (amitkriit@gmail.com)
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

#include "Frame.h"

namespace wanhive {

Frame::Frame() noexcept :
		origin { } {

}

Frame::Frame(uint64_t origin) noexcept :
		origin { origin } {

}

Frame::~Frame() {

}

uint64_t Frame::getOrigin() const noexcept {
	return origin;
}

MessageHeader& Frame::header() noexcept {
	return _header;
}

const MessageHeader& Frame::header() const noexcept {
	return _header;
}

unsigned char* Frame::buffer(unsigned int offset) noexcept {
	if (offset < MTU) {
		return (_frame.array() + offset);
	} else {
		return nullptr;
	}
}

const unsigned char* Frame::buffer(unsigned int offset) const noexcept {
	if (offset < MTU) {
		return (_frame.array() + offset);
	} else {
		return nullptr;
	}
}

unsigned char* Frame::payload(unsigned int offset) noexcept {
	if (offset < MPS) {
		return (_frame.array() + HLEN + offset);
	} else {
		return nullptr;
	}
}

const unsigned char* Frame::payload(unsigned int offset) const noexcept {
	if (offset < MPS) {
		return (_frame.array() + HLEN + offset);
	} else {
		return nullptr;
	}
}

void Frame::clear() noexcept {
	_header.clear();
	_frame.clear();
}

unsigned int Frame::getHops() const noexcept {
	return hops;
}

void Frame::setHops(unsigned int hops) noexcept {
	this->hops = hops;
}

unsigned int Frame::getLinks() const noexcept {
	return links;
}

void Frame::setLinks(unsigned int links) noexcept {
	this->links = links;
}

} /* namespace wanhive */
