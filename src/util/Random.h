/**
 * @file Random.h
 *
 * Cryptographic pseudo random number generator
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

#ifndef WH_UTIL_RANDOM_H_
#define WH_UTIL_RANDOM_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Cryptographic pseudo random number generator (PRNG)
 */
class Random {
public:
	/**
	 * Default constructor: initializes the PRNG.
	 */
	Random() noexcept;
	/**
	 * Destructor
	 */
	~Random();

	/**
	 * Generates pseudo random bytes.
	 * @param buffer pointer to the output buffer
	 * @param count number of bytes to generate
	 */
	void bytes(void *buffer, unsigned int count);
};

} /* namespace wanhive */

#endif /* WH_UTIL_RANDOM_H_ */
