/**
 * @file CircularBufferVector.h
 *
 * Circular buffer segments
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

#ifndef WH_BASE_DS_CIRCULARBUFFERVECTOR_H_
#define WH_BASE_DS_CIRCULARBUFFERVECTOR_H_
#include "BufferVector.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Data structure for vectored read/write operations on the circular buffer
 * segments.
 * @tparam X storage type
 */
template<typename X> struct CircularBufferVector {
	/*! Two segments */
	BufferVector<X> part[2];
};

}  // namespace wanhive

#endif /* WH_BASE_DS_CIRCULARBUFFERVECTOR_H_ */
