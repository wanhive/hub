/**
 * @file Config.h
 *
 * Runtime configuration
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

#ifndef WH_BASE_UNIX_CONFIG_H_
#define WH_BASE_UNIX_CONFIG_H_
#include <climits>
#include <unistd.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Runtime configuration
 */
class Config {
public:
	/**
	 * Wrapper for sysconf(3): returns system configuration at runtime.
	 * @param name option's value
	 * @return configuration value
	 */
	static long system(int name);
	/**
	 * Wrapper for fpathconf(3): returns configuration values for files.
	 * @param fd open file descriptor
	 * @param name option's value
	 * @return configuration value
	 */
	static long path(int fd, int name);
	/**
	 * Wrapper for pathconf(3):  returns configuration values for files.
	 * @param path file's pathname
	 * @param name option's value
	 * @return configuration value
	 */
	static long path(const char *path, int name);
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_CONFIG_H_ */
