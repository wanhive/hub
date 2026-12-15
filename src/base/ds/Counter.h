/**
 * @file Counter.h
 *
 * Up and down counter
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

#ifndef WH_BASE_DS_COUNTER_H_
#define WH_BASE_DS_COUNTER_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Up and down counter
 */
class Counter {
public:
	/**
	 * Default constructor: creates a zero-limit counter.
	 */
	Counter() noexcept;
	/**
	 * Constructor: creates a new counter with the given limit.
	 * @param limit counter's upper limit
	 */
	Counter(unsigned long long limit) noexcept;
	/**
	 * Destructor
	 */
	~Counter();
	/**
	 * Returns the current total count.
	 * @return total count
	 */
	unsigned long long getCount() const noexcept;
	/**
	 * Overrides the total count. This call will fail if the given value is
	 * greater than the current limit.
	 * @param count the new total count
	 * @return true on success, false otherwise (invalid count)
	 */
	bool setCount(unsigned long long count) noexcept;
	/**
	 * Returns the current upper limit.
	 * @return current limit
	 */
	unsigned long long getLimit() const noexcept;
	/**
	 * Sets a new upper limit. This call will fail if the given value is less
	 * than the current count.
	 * @param limit the new upper limit
	 * @return true on success, false otherwise (invalid limit)
	 */
	bool setLimit(unsigned long long limit) noexcept;
	/**
	 * Resets the counter: clears out the total count and sets a new limit.
	 * @param limit the new upper limit
	 */
	void reset(unsigned long long limit) noexcept;
	/**
	 * Increments the total count. This call will fail if as a result of the
	 * operation the total count will become larger than the current limit.
	 * @param step value to add to the total count
	 * @return true on success, false otherwise
	 */
	bool up(unsigned int step = 1) noexcept;
	/**
	 * Decrements the total count. This call will fail if as a result of the
	 * operation the total count will wrap around (underflow).
	 * @param step value to subtract from the total count
	 * @return true on success, false otherwise
	 */
	bool down(unsigned int step = 1) noexcept;
private:
	unsigned long long limit { };
	unsigned long long count { };
};

} /* namespace wanhive */

#endif /* WH_BASE_DS_COUNTER_H_ */
