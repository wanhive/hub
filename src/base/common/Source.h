/**
 * @file Source.h
 *
 * Base class for sources
 *
 *
 * Copyright (C) 2021 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_COMMON_SOURCE_H_
#define WH_BASE_COMMON_SOURCE_H_
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Source interface
 * @tparam X data type
 */
template<typename X> class Source {
public:
	/**
	 * Virtual destructor.
	 */
	virtual ~Source() = default;
	/**
	 * Transfers data into a given buffer.
	 * @param dest output buffer
	 * @param count output buffer's capacity
	 * @return number of elements transferred to the buffer
	 */
	virtual size_t emit(X *dest, size_t count) = 0;
	/**
	 * Transfers a single element.
	 * @param dest value store
	 * @return true on success, false on failure
	 */
	virtual bool emit(X &dest) = 0;
	/**
	 * Returns the available transfer capacity.
	 * @return available elements count
	 */
	virtual size_t available() const noexcept = 0;
	/**
	 * Empties the container and discards the content.
	 * @return true on success, false on failure
	 */
	virtual bool drain() noexcept = 0;
};

} /* namespace wanhive */

#endif /* WH_BASE_COMMON_SOURCE_H_ */
