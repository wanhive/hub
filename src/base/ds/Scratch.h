/**
 * @file Scratch.h
 *
 * Scratch buffer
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

#ifndef WH_BASE_DS_SCRATCH_H_
#define WH_BASE_DS_SCRATCH_H_
#include "BufferVector.h"
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Scratch Buffer
 * @details Usage-agnostic scratch buffer that can be reused repeatedly across
 * different contexts to avoid allocations.
 * @tparam SIZE buffer size in bytes
 */
template<unsigned int SIZE = 256> class Scratch {
public:
	/**
	 * Default constructor
	 */
	constexpr Scratch() noexcept = default;
	/**
	 * Destructor
	 */
	~Scratch() = default;
	/**
	 * Provides mutable access to the buffer.
	 * @return base pointer and byte capacity
	 */
	constexpr Cache get() noexcept {
		return {buffer, sizeof(buffer)};
	}
	/**
	 * Provides read-only access to the buffer.
	 * @return base pointer and byte capacity
	 */
	constexpr Data get() const noexcept {
		return {buffer, sizeof(buffer)};
	}
public:
	/*! Buffer's capacity in bytes */
	static constexpr unsigned int CAPACITY = SIZE;
private: //
	static_assert((SIZE > 0), "Bad scratch buffer size"); //
	alignas(max_align_t) unsigned char buffer[SIZE] { };
};

} /* namespace wanhive */

#endif /* WH_BASE_DS_SCRATCH_H_ */
