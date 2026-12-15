/**
 * @file Tokens.h
 *
 * Token Bucket
 *
 *
 * Copyright (C) 2024 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_DS_TOKENS_H_
#define WH_BASE_DS_TOKENS_H_
#include "Counter.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Token bucket implementation.
 */
class Tokens: private Counter {
public:
	/**
	 * Default constructor: creates an inactive and empty token bucket.
	 */
	Tokens() noexcept;
	/**
	 * Constructor: creates an active token bucket with the given initial count.
	 * @param count initial tokens count
	 */
	Tokens(unsigned int count) noexcept;
	/**
	 * Destructor
	 */
	~Tokens();
	/**
	 * Fills up and activates the token bucket.
	 * @param count new tokens count
	 */
	void fill(unsigned int count) noexcept;
	/**
	 * Acquires and returns all the tokens that are immediately available.
	 * @return acquired tokens
	 */
	unsigned int drain() noexcept;
	/**
	 * Acquires the given number of tokens. The call always succeeds for an
	 * inactive token bucket.
	 * @param count number of tokens to acquire
	 * @return true on success, false on failure (insufficient tokens)
	 */
	bool take(unsigned int count = 1) noexcept;
	/**
	 * Releases the given number of tokens into the bucket and activates it.
	 * @param count number of tokens to release
	 * @return true on success, false on error (overflow)
	 */
	bool add(unsigned int count) noexcept;
	/**
	 * Returns the current number of available tokens.
	 * @return number of currently available tokens
	 */
	unsigned int available() const noexcept;
private:
	bool active;
};

} /* namespace wanhive */

#endif /* WH_BASE_DS_TOKENS_H_ */
