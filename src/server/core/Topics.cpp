/*
 * Topics.cpp
 *
 * Topics repository
 *
 *
 * Copyright (C) 2020 Wanhive Systems Private Limited (info@wanhive.com)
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

#include "Topics.h"

namespace wanhive {

Topics::Topics() noexcept {

}

Topics::~Topics() {

}

bool Topics::put(unsigned int topic, const Watcher *w) noexcept {
	if ((topic >= Topic::COUNT) || !w) {
		return false;
	}

	int ret = 0;
	auto i = indexes.put( { w, topic }, ret);
	if (ret) { //Key was not present
		//Elements are always added at the list's end
		auto index = topics[topic].readSpace();
		indexes.setValue(i, index);
		topics[topic].put(w);
		return true;
	} else { //Key was already present
		return true;
	}
}

Watcher* Topics::get(unsigned int topic, unsigned int index) const noexcept {
	const Watcher *w = nullptr;
	if ((topic < Topic::COUNT) && topics[topic].get(w, index)) {
		return const_cast<Watcher*>(w);
	} else {
		return nullptr;
	}
}

void Topics::remove(unsigned int topic, const Watcher *w) noexcept {
	if ((topic >= Topic::COUNT) || !w) {
		return;
	}

	//Get the index to delete
	auto i = indexes.get( { w, topic });
	unsigned int index = 0;
	if (!indexes.getValue(i, index)) {
		return;
	}

	//Remove from the containers
	indexes.remove(i);
	topics[topic].remove(index);

	//Adjust replacement's index
	const Watcher *s = nullptr;
	if (!topics[topic].get(s, index)) { //The last entry
		return;
	} else {
		unsigned int tmp;
		indexes.hmReplace( { s, topic }, index, tmp);
	}
}

bool Topics::contains(unsigned int topic, const Watcher *w) const noexcept {
	return (topic < Topic::COUNT) && w && indexes.contains( { w, topic });
}

unsigned int Topics::count(unsigned int topic) const noexcept {
	if (topic < Topic::COUNT) {
		return topics[topic].readSpace();
	} else {
		return 0;
	}
}

void Topics::clear() noexcept {
	for (unsigned int i = 0; i < Topic::COUNT; i++) {
		topics[i].clear();
	}

	indexes.clear();
}

} /* namespace wanhive */
