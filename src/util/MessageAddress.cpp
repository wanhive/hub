/*
 * MessageAddress.cpp
 *
 * Message's address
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

#include "MessageAddress.h"
#include "../base/ds/Serializer.h"

namespace wanhive {

MessageAddress::MessageAddress() noexcept :
		label { }, source { }, destination { } {

}

MessageAddress::MessageAddress(uint64_t source, uint64_t destination,
		uint64_t label) noexcept :
		label { label }, source { source }, destination { destination } {

}

MessageAddress::MessageAddress(const unsigned char *data) noexcept {
	read(data);
}

MessageAddress::~MessageAddress() {

}

uint64_t MessageAddress::getLabel() const noexcept {
	return label;
}

void MessageAddress::setLabel(uint64_t label) noexcept {
	this->label = label;
}

uint64_t MessageAddress::getSource() const noexcept {
	return source;
}

void MessageAddress::setSource(uint64_t source) noexcept {
	this->source = source;
}

uint64_t MessageAddress::getDestination() const noexcept {
	return destination;
}

void MessageAddress::setDestination(uint64_t destination) noexcept {
	this->destination = destination;
}

void MessageAddress::get(uint64_t &source, uint64_t &destination) const noexcept {
	source = getSource();
	destination = getDestination();
}

void MessageAddress::set(uint64_t source, uint64_t destination) noexcept {
	setSource(source);
	setDestination(destination);
}

bool MessageAddress::equals(uint64_t source,
		uint64_t destination) const noexcept {
	return (getSource() == source) && (getDestination() == destination);
}

bool MessageAddress::equals(uint64_t source, uint64_t destination,
		uint64_t label) const noexcept {
	return (getLabel() == label) && equals(source, destination);
}

bool MessageAddress::equals(const MessageAddress &address) const noexcept {
	return equals(address.getSource(), address.getDestination(),
			address.getLabel());
}

void MessageAddress::read(const unsigned char *data) noexcept {
	setLabel(readLabel(data));
	setSource(readSource(data));
	setDestination(readDestination(data));
}

void MessageAddress::write(unsigned char *data) const noexcept {
	writeLabel(data, getLabel());
	writeSource(data, getSource());
	writeDestination(data, getDestination());
}

uint64_t MessageAddress::readLabel(const unsigned char *data) noexcept {
	return Serializer::unpacku64(data);
}

void MessageAddress::writeLabel(unsigned char *data, uint64_t label) noexcept {
	Serializer::packi64(data, label);
}

uint64_t MessageAddress::readSource(const unsigned char *data) noexcept {
	return Serializer::unpacku64(data + 8);
}

void MessageAddress::writeSource(unsigned char *data, uint64_t source) noexcept {
	Serializer::packi64(data + 8, source);
}

uint64_t MessageAddress::readDestination(const unsigned char *data) noexcept {
	return Serializer::unpacku64(data + 16);
}

void MessageAddress::writeDestination(unsigned char *data,
		uint64_t destination) noexcept {
	Serializer::packi64(data + 16, destination);
}

} /* namespace wanhive */
