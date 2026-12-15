/**
 * @file User.h
 *
 * User ID management of the calling process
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

#ifndef WH_BASE_UNIX_USER_H_
#define WH_BASE_UNIX_USER_H_
#include <sys/types.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * User ID management of the calling process
 */
class User {
public:
	/**
	 * Wrapper for getuid(2): returns the real user ID.
	 * @return real user identifier
	 */
	static uid_t getReal() noexcept;
	/**
	 * Wrapper for geteuid(2): returns the effective user ID.
	 * @return effective user identifier
	 */
	static uid_t getEffective() noexcept;
	/**
	 * Wrapper for setuid(2): sets the user ID.
	 * @param uid new user identifier
	 */
	static void set(uid_t uid);
	/**
	 * Wrapper for setreuid(2): sets real and effective user IDs.
	 * @param real real user identifier
	 * @param effective effective user identifier
	 */
	static void set(uid_t real, uid_t effective);
	/**
	 * Wrapper for seteuid(2): sets effective user ID.
	 * @param uid effective user identifier
	 */
	static void setEffective(uid_t uid);
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_USER_H_ */
