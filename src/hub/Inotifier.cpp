/*
 * Inotifier.cpp
 *
 * File system watcher
 *
 *
 * Copyright (C) 2019 Amit Kumar (amitkriit@gmail.com)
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

#include "Inotifier.h"
#include "Hub.h"
#include "../base/unix/SystemException.h"
#include "../reactor/Reactor.h"

namespace wanhive {

Inotifier::Inotifier(bool blocking) {
	auto fd = inotify_init1(!blocking ? IN_NONBLOCK : 0);
	if (fd != -1) {
		Descriptor::set(fd);
	} else {
		throw SystemException();
	}
}

Inotifier::~Inotifier() {

}

void Inotifier::start() {

}

void Inotifier::stop() noexcept {

}

bool Inotifier::callback(void *arg) noexcept {
	if (getReference() != nullptr) {
		Handler<Inotifier> *h = static_cast<Hub*>(getReference());
		return h->handle(this);
	} else {
		return false;
	}
}

bool Inotifier::publish(void *arg) noexcept {
	return false;
}

int Inotifier::add(const char *pathname, uint32_t mask) {
	auto wd = inotify_add_watch(Descriptor::get(), pathname, mask);
	if (wd != -1) {
		return wd;
	} else {
		throw SystemException();
	}
}

void Inotifier::remove(int identifier) {
	if (inotify_rm_watch(Descriptor::get(), identifier)) {
		throw SystemException();
	}
}

ssize_t Inotifier::read() {
	//Clear out the old notifications
	offset = 0;
	limit = 0;

	//Read new notifications
	auto nRead = Descriptor::read(buffer, sizeof(buffer));
	if (nRead != -1) {
		limit = nRead;
	}
	return nRead;
}

const InotifyEvent* Inotifier::next() noexcept {
	if (limit && offset < limit) {
		auto event = (InotifyEvent*) (buffer + offset);
		offset += sizeof(InotifyEvent) + event->len;
		return event;
	} else {
		return nullptr;
	}
}

int Inotifier::getWatchDescriptor(const InotifyEvent *e) noexcept {
	return e ? e->wd : -1;
}

uint32_t Inotifier::getMask(const InotifyEvent *e) noexcept {
	return e ? e->mask : 0;
}

uint32_t Inotifier::getCookie(const InotifyEvent *e) noexcept {
	return e ? e->cookie : 0;
}

const char* Inotifier::getFileName(const InotifyEvent *e) noexcept {
	return (e && e->len) ? e->name : "";
}

} /* namespace wanhive */
