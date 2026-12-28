/*
 * Watcher.cpp
 *
 * Resource descriptor and request handler
 *
 *
 * Copyright (C) 2018 Amit Kumar (amitkriit@gmail.com)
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

#include "Watcher.h"
#include "../base/common/Exception.h"

namespace wanhive {

Watcher::Watcher() noexcept :
		Descriptor() {
}

Watcher::Watcher(int fd) noexcept :
		Descriptor(fd) {
}

Watcher::~Watcher() {

}

void Watcher::setTopic(unsigned int index) noexcept {

}

void Watcher::clearTopic(unsigned int index) noexcept {

}

bool Watcher::testTopic(unsigned int index) const noexcept {
	return false;
}

unsigned long long Watcher::getOption(int name) const noexcept {
	return 0;
}

void Watcher::setOption(int name, unsigned long long value) noexcept {

}

bool Watcher::ready() const noexcept {
	return Descriptor::ready(testFlags(WATCHER_OUT));
}

FileHandle<Reactor> Watcher::get() const noexcept {
	return FileHandle<Reactor> { Descriptor::get() };
}

Staging* Watcher::staging() noexcept {
	return nullptr;
}

const Staging* Watcher::staging() const noexcept {
	return nullptr;
}

Cache Watcher::scratch() noexcept {
	return Cache { };
}

Data Watcher::scratch() const noexcept {
	return Data { };
}

} /* namespace wanhive */
