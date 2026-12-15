/*
 * Finger.cpp
 *
 * Finger implementation for the Chord (distributed hash table)
 *
 *
 * Copyright (C) 2019 Wanhive Systems Private Limited (info@wanhive.com)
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

#include "Finger.h"

namespace wanhive {

Finger::Finger() noexcept {
}

Finger::~Finger() {

}

unsigned int Finger::getStart() const noexcept {
	return start;
}

void Finger::setStart(unsigned int start) noexcept {
	this->start = start;
}

unsigned int Finger::getId() const noexcept {
	return id;
}

void Finger::setId(unsigned int id) noexcept {
	this->id = id;
}

unsigned int Finger::getPrior() const noexcept {
	return prior;
}

void Finger::setPrior(unsigned int prior) noexcept {
	this->prior = prior;
}

bool Finger::isConnected() const noexcept {
	return connected;
}

void Finger::setConnected(bool connected) noexcept {
	this->connected = connected;
}

bool Finger::isConsistent() const noexcept {
	return getId() == getPrior();
}

unsigned int Finger::commit() noexcept {
	auto old = getPrior();
	setPrior(getId());
	return old;
}

} /* namespace wanhive */
