/**
 * @file Topics.h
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

#ifndef WH_SERVER_CORE_TOPICS_H_
#define WH_SERVER_CORE_TOPICS_H_
#include "../../base/ds/Khash.h"
#include "../../base/ds/ReadyList.h"
#include "../../base/ds/Twiddler.h"
#include "../../hub/Topic.h"
#include "../../reactor/Watcher.h"
#include <cstdint>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Topics repository
 */
class Topics {
public:
	/**
	 * Constructor: creates an empty repository.
	 */
	Topics() noexcept;
	/**
	 * Destructor
	 */
	~Topics();
	/**
	 * Associates a watcher to a topic.
	 * @param topic topic's identifier
	 * @param w watcher's pointer
	 * @return true on success, false on error
	 */
	bool put(unsigned int topic, const Watcher *w) noexcept;
	/**
	 * Goes through the list of watchers associated with a topic.
	 * @param topic topic's identifier
	 * @param index list's index
	 * @return watcher at the current index, nullptr on error
	 */
	Watcher* get(unsigned int topic, unsigned int index) const noexcept;
	/**
	 * Dissociates a watcher from a topic.
	 * @param topic topic's identifier
	 * @param w watcher's pointer
	 */
	void remove(unsigned int topic, const Watcher *w) noexcept;
	/**
	 * Checks a watcher's association with a topic.
	 * @param topic topic's identifier
	 * @param w watcher's pointer
	 * @return true if associated, false otherwise
	 */
	bool contains(unsigned int topic, const Watcher *w) const noexcept;
	/**
	 * Returns the number of watchers associated with a topic.
	 * @param topic topic's identifier
	 * @return association count
	 */
	unsigned int count(unsigned int topic) const noexcept;
	/**
	 * Clears all associations.
	 */
	void clear() noexcept;
private:
	struct Key {
		const Watcher *w;
		unsigned int topic;
	};

	struct HFN {
		unsigned int operator()(const Key &key) const noexcept {
			return Twiddler::hash(reinterpret_cast<uintptr_t>(key.w), key.topic);
		}
	};

	struct EQFN {
		bool operator()(const Key &k1, const Key &k2) const noexcept {
			return ((k1.w == k2.w) && (k1.topic == k2.topic));
		}
	};

	ReadyList<const Watcher*> topics[Topic::COUNT];
	Kmap<Key, unsigned int, HFN, EQFN> indexes;
};

} /* namespace wanhive */

#endif /* WH_SERVER_CORE_TOPICS_H_ */
