/**
 * @file System.h
 *
 * Basic system information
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

#ifndef WH_BASE_SYSTEM_H_
#define WH_BASE_SYSTEM_H_
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Basic system information
 */
class System {
public:
	/**
	 * Returns the executable file's (running in the current process) directory.
	 * @param buffer stores directory's path
	 * @param length buffer's size in bytes
	 * @return buffer's pointer
	 */
	static const char* executableDirectory(char *buffer, size_t length);
	/**
	 * Returns the current working directory.
	 * @param buffer stores directory's path
	 * @param length buffer's size in bytes
	 * @return buffer's pointer
	 */
	static char* currentWorkingDirectory(char *buffer, size_t length);
	/**
	 * Returns an environment variable's value.
	 * @param name environment variable's name
	 * @return pointer to the value string (possibly nullptr).
	 */
	static const char* getEnvironment(const char *name) noexcept;
};

} /* namespace wanhive */

#endif /* WH_BASE_SYSTEM_H_ */
