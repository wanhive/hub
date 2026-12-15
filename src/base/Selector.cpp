/*
 * Selector.cpp
 *
 * IO multiplexer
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

#include "Selector.h"
#include "unix/SystemException.h"
#include <cerrno>
#include <signal.h>
#include <unistd.h>

namespace wanhive {

Selector::Selector() noexcept {

}

Selector::Selector(unsigned int events, bool signal) {
	initialize(events, signal);
}

Selector::~Selector() {
	close();
}

void Selector::initialize(unsigned int events, bool signal) {
	//Strictly maintain the sequence to prevent resource leak
	close();
	selected.initialize(events);
	selected.rewind(); //Nothing to read yet
	mask = (signal ? &signals : nullptr);
	create();
}

void Selector::add(int fd, uint32_t events, void *handle) {
	epoll_event event;
	event.events = events;
	event.data.ptr = handle;

	if (epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &event)) {
		throw SystemException();
	}
}

void Selector::modify(int fd, uint32_t events, void *handle) {
	epoll_event event;
	event.events = events;
	event.data.ptr = handle;

	if (epoll_ctl(epfd, EPOLL_CTL_MOD, fd, &event)) {
		throw SystemException();
	}
}

void Selector::remove(int fd) {
	epoll_event event;
	if (epoll_ctl(epfd, EPOLL_CTL_DEL, fd, &event)) {
		throw SystemException();
	}
}

unsigned int Selector::select(int timeout) {
	_interrupted = false;
	_expired = false;
	selected.clear();
	auto n = epoll_pwait(epfd, selected.offset(), selected.space(), timeout,
			mask);
	if (n > 0) {
		selected.setIndex(selected.getIndex() + n);
	}
	//Rewind the buffer, for reading
	selected.rewind();

	if (n > 0) {
		return n;
	} else if (n == 0) {
		//Timed out
		_expired = true;
		return n;
	} else if (errno == EINTR) {
		//Received a signal
		_interrupted = true;
		return 0;
	} else {
		//Error
		throw SystemException();
	}
}

bool Selector::expired() const noexcept {
	return _expired;
}

bool Selector::interrupted() const noexcept {
	return _interrupted;
}

const SelectionEvent* Selector::next() noexcept {
	return selected.get();
}

void* Selector::attachment(const SelectionEvent *se) noexcept {
	return se ? se->data.ptr : nullptr;
}

uint32_t Selector::events(const SelectionEvent *se) noexcept {
	return se ? se->events : 0;
}

void Selector::create() {
	//Maintain the order to prevent resource (descriptor) leak
	if (sigemptyset(&signals) == -1) {
		throw SystemException();
	} else if ((epfd = epoll_create1(0)) == -1) {
		throw SystemException();
	} else {
		return;
	}
}

int Selector::close() noexcept {
	int ret = 0;
	if (epfd != -1) {
		ret = ::close(epfd);
	}
	mask = nullptr;
	epfd = -1;
	_interrupted = false;
	_expired = false;
	return ret;
}

} /* namespace wanhive */
