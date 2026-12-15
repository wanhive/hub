/**
 * @file WorkingDirectory.h
 *
 * Working directory management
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

#ifndef WH_BASE_UNIX_WORKINGDIRECTORY_H_
#define WH_BASE_UNIX_WORKINGDIRECTORY_H_
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Working directory management
 */
class WorkingDirectory {
public:
	/**
	 * Wrapper for chdir(2): changes working directory.
	 * @param path new working directory's pathname
	 */
	static void set(const char *path);
	/**
	 * Wrapper for fchdir(2): changes working directory.
	 * @param fd new working directory's descriptor
	 */
	static void set(int fd);
	/**
	 * Wrapper for getcwd(3): returns the current working directory.
	 * @param buffer stores the current working directory's pathname
	 * @param size buffer's size in bytes
	 * @return pointer to the output string
	 */
	static char* get(char *buffer, size_t size);
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_WORKINGDIRECTORY_H_ */
