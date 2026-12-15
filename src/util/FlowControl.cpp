/*
 * FlowControl.cpp
 *
 * Message flow control
 *
 *
 * Copyright (C) 2021 Amit Kumar (amitkriit@gmail.com)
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

#include "FlowControl.h"

namespace wanhive {

FlowControl::FlowControl() noexcept {

}

FlowControl::~FlowControl() {

}

uint64_t FlowControl::getSource() const noexcept {
	return source;
}

void FlowControl::setSource(uint64_t source) noexcept {
	this->source = source;
}

uint16_t FlowControl::getSequenceNumber() const noexcept {
	return this->sequenceNumber;
}

uint16_t FlowControl::nextSequenceNumber() noexcept {
	if (!sequenceNumber) {
		sequenceNumber = 1;
	}
	return sequenceNumber++;
}

void FlowControl::setSequenceNumber(uint16_t sequenceNumber) noexcept {
	this->sequenceNumber = sequenceNumber;
}

uint8_t FlowControl::getSession() const noexcept {
	return session;
}

void FlowControl::setSession(uint8_t session) noexcept {
	this->session = session;
}

} /* namespace wanhive */
