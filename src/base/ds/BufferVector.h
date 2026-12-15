/**
 * @file BufferVector.h
 *
 * Buffer vector
 *
 *
 * Copyright (C) 2022 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_DS_BUFFERVECTOR_H_
#define WH_BASE_DS_BUFFERVECTOR_H_
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Data structure for vectored read/write operations on linear buffers.
 * @tparam X storage type
 */
template<typename X> struct BufferVector {
	/*! Base pointer */
	X *base;
	/*! Elements count */
	size_t length;
};

/**
 * Mutable binary data.
 */
using Cache = BufferVector<unsigned char>;

/**
 * Immutable binary data.
 */
using Data = BufferVector<const unsigned char>;

}  // namespace wanhive

#endif /* WH_BASE_DS_BUFFERVECTOR_H_ */
