/**
 * @file PSession.h
 *
 * Job control: session management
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

#ifndef WH_BASE_UNIX_PSESSION_H_
#define WH_BASE_UNIX_PSESSION_H_
#include <sys/types.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Job control: session management
 */
class PSession {
public:
	/**
	 * Wrapper for setsid(2): creates a new session.
	 * @return new session identifier
	 */
	static pid_t create();
	/**
	 * Returns session identifier of the calling process.
	 * @return session identifier
	 */
	static pid_t get() noexcept;
	/**
	 * Wrapper for getsid(2): returns the session ID of a process.
	 * @param pid process's identifier
	 * @return session identifier
	 */
	static pid_t get(pid_t pid);
	//-----------------------------------------------------------------
	/**
	 * Wrapper for tcgetpgrp(3): returns the foreground process group ID.
	 * @param fd controlling terminal's descriptor
	 * @return foreground process group's identifier
	 */
	static pid_t getForegroundGroup(int fd);
	/**
	 * Wrapper for tcsetpgrp(3): sets the foreground process group ID.
	 * @param fd controlling terminal's descriptor
	 * @param groupId foreground process group's identifier
	 */
	static void setForegroundGroup(int fd, pid_t groupId);
	/**
	 * Wrapper for tcgetsid(3): returns the controlling terminal's session ID.
	 * @param fd controlling terminal's descriptor
	 * @return session leader's process group identifier
	 */
	static pid_t getLeader(int fd);
public:
	/** Controlling terminal's pathname */
	static inline const char TERMINAL[] = "/dev/tty";
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_PSESSION_H_ */
