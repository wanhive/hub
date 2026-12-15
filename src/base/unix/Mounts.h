/**
 * @file Mounts.h
 *
 * Mounted file systems information
 *
 *
 * Copyright (C) 2025 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_UNIX_MOUNTS_H_
#define WH_BASE_UNIX_MOUNTS_H_
#include <cstdio>
#include <mntent.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Provides information about currently mounted file systems.
 */
class Mounts {
public:
	/**
	 * Constructor: opens the /proc/mounts special file stream for reading.
	 */
	Mounts();
	/**
	 * Destructor: closes the file stream.
	 */
	~Mounts();
	/**
	 * Reads the next file system description (wrapper for getmntent(3)). This
	 * function overwrites a static memory area on subsequent calls.
	 * @return pointer to description structure on success, nullptr on failure
	 */
	mntent* next() noexcept;
private:
	void open();
	void close() noexcept;
private:
	FILE *fp { };
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_MOUNTS_H_ */
