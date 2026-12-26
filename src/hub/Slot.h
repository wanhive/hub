/**
 * @file Slot.h
 *
 * Scratch buffer slot
 *
 *
 * Copyright (C) 2026 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_HUB_SLOT_H_
#define WH_HUB_SLOT_H_
#include "../base/ds/BufferVector.h"
#include "../base/ds/Twiddler.h"
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Scratch buffer slot
 * @details Utility class for aligned single-object lifetime operations inside
 * a usage-agnostic scratch buffer.
 */
class Slot {
public:
	/**
	 * Constructs an object in-place inside a Cache slot.
	 * @tparam T storage type
	 * @tparam Args variadic template argument
	 * @param cache buffer's pointer and capacity
	 * @param args constructor's arguments
	 * @return newly created object's pointer, nullptr on error
	 */
	template<typename T, typename ... Args>
	static T* create(Cache cache, Args &&... args) {
		if (Twiddler::fits(cache.base, cache.length, alignof(T), sizeof(T))) {
			return ::new (static_cast<void*>(cache.base)) T(
					std::forward<Args>(args)...);
		} else {
			return nullptr;
		}
	}
	/**
	 * Destroys an active object inside a Cache slot.
	 * @tparam T storage type
	 * @param cache buffer's pointer and capacity
	 * @throw
	 */
	template<typename T>
	static void free(Cache cache) noexcept (std::is_nothrow_destructible_v<T>) {
		if (Twiddler::fits(cache.base, cache.length, alignof(T), sizeof(T))) {
			std::destroy_at(std::launder(reinterpret_cast<T*>(cache.base)));
		}
	}
	//-----------------------------------------------------------------
	/**
	 * Returns a laundered mutable pointer to an active object in the slot.
	 * @tparam T storage type
	 * @param cache buffer's pointer and capacity
	 * @return active object's pointer, nullptr on error
	 */
	template<typename T>
	static T* get(Cache cache) noexcept {
		if (Twiddler::fits(cache.base, cache.length, alignof(T), sizeof(T))) {
			return std::launder(reinterpret_cast<T*>(cache.base));
		} else {
			return nullptr;
		}
	}
	/**
	 * Returns a laundered read-only pointer to an active object in the slot.
	 * @tparam T storage type
	 * @param data buffer's pointer and capacity
	 * @return active object's pointer, nullptr on error
	 */
	template<typename T>
	static const T* get(Data data) noexcept {
		if (Twiddler::fits(data.base, data.length, alignof(T), sizeof(T))) {
			return std::launder(reinterpret_cast<const T*>(data.base));
		} else {
			return nullptr;
		}
	}
};

} /* namespace wanhive */

#endif /* WH_HUB_SLOT_H_ */
