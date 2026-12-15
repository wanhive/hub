/**
 * @file PGroup.h
 *
 * Job control: process group management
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

#ifndef WH_BASE_UNIX_PGROUP_H_
#define WH_BASE_UNIX_PGROUP_H_
#include <sys/types.h>
#include <unistd.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Job control: process group management
 */
class PGroup {
public:
	/**
	 * Returns calling process's group ID.
	 * @return group identifier
	 */
	static pid_t get() noexcept;
	/**
	 * Wrapper for getpgid(2): Returns a process's group ID.
	 * @param processId process's identifier
	 * @return group identifier
	 */
	static pid_t get(pid_t processId);
	/**
	 * Sets calling process's group ID to its process ID.
	 */
	static void set();
	/**
	 * Sets calling process's group ID.
	 * @param groupId new group identifier
	 */
	static void set(pid_t groupId);
	/**
	 * Wrapper for setpgid(2): sets a process's group ID.
	 * @param processId process's identifier
	 * @param groupId new group identifier
	 */
	static void set(pid_t processId, pid_t groupId);
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_PGROUP_H_ */
