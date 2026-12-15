/**
 * @file Group.h
 *
 * Group ID management of the calling process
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

#ifndef WH_BASE_UNIX_GROUP_H_
#define WH_BASE_UNIX_GROUP_H_
#include <sys/types.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Group ID management of the calling process
 */
class Group {
public:
	/**
	 * Wrapper for getgid(2): returns the real group ID.
	 * @return real group identifier
	 */
	static gid_t getReal() noexcept;
	/**
	 * Wrapper for getegid(2): returns the effective group ID.
	 * @return effective group identifier
	 */
	static gid_t getEffective() noexcept;
	/**
	 * Wrapper for setgid(2): sets the group ID.
	 * @param gid new group identifier
	 */
	static void set(gid_t gid);
	/**
	 * Wrapper for setregid(2): sets real and effective group IDs.
	 * @param real new real group identifier
	 * @param effective new effective group identifier
	 */
	static void set(gid_t real, gid_t effective);
	/**
	 * Wrapper for setegid(2): sets effective group ID.
	 * @param gid new effective group identifier
	 */
	static void setEffective(gid_t gid);
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_GROUP_H_ */
