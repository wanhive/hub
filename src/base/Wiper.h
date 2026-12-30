/**
 * @file Wiper.h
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

#ifndef WH_BASE_WIPER_H_
#define WH_BASE_WIPER_H_
#include "ds/BufferVector.h"
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Wiper types
 */
enum class WiperType {
	NORMAL,/**< NORMAL (for normal data) */
	SECURE /**< SECURE (for sensitive data) */
};
/**
 * @brief Memory Wiper
 * @details Fills a memory location with zeroes.
 */
class Wiper {
public:
	/**
	 * Default constructor: creates a normal wiper instance.
	 */
	Wiper() noexcept;
	/**
	 * Constructor: creates wiper of a given type.
	 * @param type wiper type
	 */
	Wiper(WiperType type) noexcept;
	/**
	 * Destructor
	 */
	~Wiper();
	/**
	 * Fills a memory location with zeroes.
	 * @param pointer base pointer
	 * @param size size in bytes
	 */
	void wipe(void *pointer, size_t size) const noexcept;
	/**
	 * Fills a memory location with zeroes.
	 * @param cache base pointer and size in bytes
	 */
	void wipe(Cache cache) const noexcept;
private:
	const WiperType type;
};

} /* namespace wanhive */

#endif /* WH_BASE_WIPER_H_ */
