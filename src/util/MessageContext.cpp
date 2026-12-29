/*
 * MessageContext.cpp
 *
 * Message's context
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

#include "MessageContext.h"
#include "../base/ds/Serializer.h"

namespace wanhive {

MessageContext::MessageContext() noexcept :
		command { }, qualifier { }, status { } {

}

MessageContext::MessageContext(uint8_t command, uint8_t qualifier,
		uint8_t status) noexcept :
		command { command }, qualifier { qualifier }, status { status } {

}

MessageContext::MessageContext(const unsigned char *data) noexcept {
	read(data);
}

MessageContext::~MessageContext() {

}

uint8_t MessageContext::getCommand() const noexcept {
	return command;
}

void MessageContext::setCommand(uint8_t command) noexcept {
	this->command = command;
}

uint8_t MessageContext::getQualifier() const noexcept {
	return qualifier;
}

void MessageContext::setQualifier(uint8_t qualifier) noexcept {
	this->qualifier = qualifier;
}

uint8_t MessageContext::getStatus() const noexcept {
	return status;
}

void MessageContext::setStatus(uint8_t status) noexcept {
	this->status = status;
}

void MessageContext::get(uint8_t &command, uint8_t &qualifier,
		uint8_t &status) const noexcept {
	command = getCommand();
	qualifier = getQualifier();
	status = getStatus();
}

void MessageContext::set(uint8_t command, uint8_t qualifier,
		uint8_t status) noexcept {
	setCommand(command);
	setQualifier(qualifier);
	setStatus(status);
}

bool MessageContext::equals(uint8_t command) const noexcept {
	return (getCommand() == command);
}

bool MessageContext::equals(uint8_t command, uint8_t qualifier) const noexcept {
	return equals(command) && (getQualifier() == qualifier);
}

bool MessageContext::equals(uint8_t command, uint8_t qualifier,
		uint8_t status) const noexcept {
	return equals(command, qualifier) && (getStatus() == status);
}

bool MessageContext::equals(const MessageContext &context) const noexcept {
	return equals(context.getCommand(), context.getQualifier(),
			context.getStatus());
}

void MessageContext::read(const unsigned char *data) noexcept {
	setCommand(readCommand(data));
	setQualifier(readQualifier(data));
	setStatus(readStatus(data));
}

void MessageContext::write(unsigned char *data) const noexcept {
	writeCommand(data, getCommand());
	writeQualifier(data, getQualifier());
	writeStatus(data, getStatus());
}

uint8_t MessageContext::readCommand(const unsigned char *data) noexcept {
	return Serializer::unpacku8(data);
}

void MessageContext::writeCommand(unsigned char *data, uint8_t command) noexcept {
	Serializer::packi8(data, command);
}

uint8_t MessageContext::readQualifier(const unsigned char *data) noexcept {
	return Serializer::unpacku8(data + 1);
}

void MessageContext::writeQualifier(unsigned char *data,
		uint8_t qualifier) noexcept {
	Serializer::packi8(data + 1, qualifier);
}

uint8_t MessageContext::readStatus(const unsigned char *data) noexcept {
	return Serializer::unpacku8(data + 2);
}

void MessageContext::writeStatus(unsigned char *data, uint8_t status) noexcept {
	Serializer::packi8(data + 2, status);
}

} /* namespace wanhive */
