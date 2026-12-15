/*
 * Reactor.cpp
 *
 * Synchronous event selector and dispatcher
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

#include "Reactor.h"

namespace wanhive {

Reactor::Reactor() noexcept {

}

Reactor::Reactor(unsigned int events, bool signal) {
	selector.initialize(events, signal);
}

Reactor::~Reactor() {

}

void Reactor::initialize(unsigned int events, bool signal) {
	timeout = -1;
	selector.initialize(events, signal);
	active.initialize();
}

void Reactor::add(Watcher *w, uint32_t events) {
	if (w && !w->testFlags(WATCHER_RUNNING)) {
		admit(w);

		events |= (EnumValue(IO_CLOSE) | EnumValue(TRIGGER_EDGE));
		selector.add(w->get(), events, w);

		w->setFlags(WATCHER_RUNNING);
	} else {
		throw Exception(EX_ARGUMENT);
	}
}

void Reactor::modify(Watcher *w, uint32_t events) {
	if (w && w->testFlags(WATCHER_RUNNING)) {
		events |= (EnumValue(IO_CLOSE) | EnumValue(TRIGGER_EDGE));
		selector.modify(w->get(), events, w);
	} else {
		throw Exception(EX_ARGUMENT);
	}
}

bool Reactor::disable(Watcher *w) noexcept {
	if (!w || !w->testFlags(WATCHER_RUNNING)) {
		//Nothing to do
		return false;
	} else if (w->testFlags(WATCHER_READY)) {
		w->setFlags(WATCHER_INVALID);
		return true;
	} else {
		remove(w);
		return false;
	}
}

void Reactor::poll(bool block) {
	auto to = (active.isEmpty() && block) ? timeout : 0;
	selector.select(to);

	const SelectionEvent *se;
	while ((se = selector.next())) {
		Watcher *watcher = (Watcher*) Selector::attachment(se);
		watcher->setEvents(Selector::events(se));

		//An error occurred
		if (watcher->testEvents(IO_ERROR)) {
			watcher->setFlags(WATCHER_INVALID);
		}

		//Put the watcher into the ready list if it can do useful work
		retain(watcher, watcher->ready());
	}
}

void Reactor::dispatch() noexcept {
	//Need <count> because the list is modified inside the while loop
	auto count = active.readSpace();
	while (count--) { //postfix --
		Watcher *watcher = eject();
		if (watcher->testFlags(WATCHER_INVALID)) {
			remove(watcher);
		} else {
			retain(watcher, react(watcher));
		}
	}
}

void Reactor::retain(Watcher *w, bool condition) noexcept {
	if (condition && w && !w->testFlags(WATCHER_READY)) {
		w->setFlags(WATCHER_READY);
		active.put(w);
	}
}

bool Reactor::expired() const noexcept {
	return selector.expired();
}

bool Reactor::interrupted() const noexcept {
	return selector.interrupted();
}

int Reactor::getTimeout() const noexcept {
	return timeout;
}

void Reactor::setTimeout(int timeout) noexcept {
	this->timeout = timeout;
}

Watcher* Reactor::eject() noexcept {
	Watcher *w = nullptr;
	if (active.get(w)) {
		w->clearFlags(WATCHER_READY);
	}
	return w;
}

void Reactor::remove(Watcher *w) noexcept {
	try {
		selector.remove(w->get());
		w->clearFlags(WATCHER_RUNNING);
		expel(w);
	} catch (const BaseException &e) {
		abort();
	}
}

} /* namespace wanhive */
