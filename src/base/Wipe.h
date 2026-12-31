/**
 * @file Wipe.h
 *
 * Memory wiper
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

#ifndef WH_BASE_WIPE_H_
#define WH_BASE_WIPE_H_
#include "ds/BufferVector.h"
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Memory Wiper
 * @details Fills a memory location with zeroes.
 */
class Wipe {
public:
	/**
	 * Overwrites memory location with zeroes.
	 * @param cache base pointer and size in bytes
	 */
	static void clear(Cache cache);
	/**
	 * Overwrites memory location with zeroes.
	 * @param pointer base pointer
	 * @param size size in bytes
	 */
	static void clear(void *pointer, size_t size);
	/**
	 * Overwrites memory location with zeroes to wipe sensitive data.
	 * @param cache base pointer and size in bytes
	 */
	static void cleanse(Cache cache);
	/**
	 * Overwrites memory location with zeroes to wipe sensitive data.
	 * @param pointer base pointer
	 * @param size size in bytes
	 */
	static void cleanse(void *pointer, size_t size);
};

} /* namespace wanhive */

#endif /* WH_BASE_WIPE_H_ */
