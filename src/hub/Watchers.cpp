/*
 * Watchers.cpp
 *
 * Hash table of watchers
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

#include "Watchers.h"

namespace wanhive {

Watchers::Watchers() noexcept {

}

Watchers::~Watchers() {

}

bool Watchers::contains(unsigned long long key) const noexcept {
	return watchers.contains(key);
}

Watcher* Watchers::select(unsigned long long key) const noexcept {
	Watcher *w = nullptr;
	watchers.hmGet(key, w);
	return w;
}

bool Watchers::insert(unsigned long long key, Watcher *watcher) noexcept {
	if (watcher && watchers.hmPut(key, watcher)) {
		watcher->setUid(key);
		return true;
	} else {
		return false;
	}
}

bool Watchers::insert(Watcher *watcher) noexcept {
	return watcher && insert(watcher->getUid(), watcher);
}

Watcher* Watchers::replace(unsigned long long key, Watcher *watcher) noexcept {
	if (watcher) {
		Watcher *old = nullptr;
		watchers.hmReplace(key, watcher, old);
		watcher->setUid(key);
		return old;
	} else {
		return nullptr;
	}
}

Watcher* Watchers::replace(Watcher *watcher) noexcept {
	if (watcher) {
		Watcher *old = nullptr;
		watchers.hmReplace(watcher->getUid(), watcher, old);
		return old;
	} else {
		return nullptr;
	}
}

void Watchers::remove(unsigned long long key) noexcept {
	watchers.removeKey(key);
}

bool Watchers::move(unsigned long long first, unsigned long long second,
		Watcher *(&w)[2], bool swap) noexcept {

	unsigned int iterators[2];
	auto success = watchers.hmSwap(first, second, iterators, swap);

	w[0] = nullptr;
	w[1] = nullptr;
	watchers.getValue(iterators[0], w[0]);
	watchers.getValue(iterators[1], w[1]);

	if (success) {
		if (w[0]) {
			w[0]->setUid(first);
		}

		if (w[1]) {
			w[1]->setUid(second);
		}
	}

	return success;
}

void Watchers::iterate(int (*fn)(Watcher*, void*), void *arg) {
	itfn = fn;
	itfnarg = arg;
	watchers.iterate(Watchers::_iterator, this);
}

int Watchers::_iterator(unsigned int index, void *arg) {
	auto ws = static_cast<Watchers*>(arg);
	if (ws->itfn) {
		Watcher *w = nullptr;
		ws->watchers.getValue(index, w);
		return ws->itfn(w, ws->itfnarg);
	} else {
		return -1;
	}
}

} /* namespace wanhive */
