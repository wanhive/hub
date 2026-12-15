/**
 * @file Fcntl.h
 *
 * File descriptor operations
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

#ifndef WH_BASE_UNIX_FCNTL_H_
#define WH_BASE_UNIX_FCNTL_H_
#include <fcntl.h>
#include <unistd.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * File descriptor operations
 * @ref fcntl(2)
 */
class Fcntl {
public:
	/**
	 * Duplicates a file descriptor.
	 * @param fd file descriptor to duplicate
	 * @param closeOnExec true to set the close-on-exec descriptor flag on the
	 * new file descriptor, false otherwise.
	 * @return new file descriptor's value
	 */
	static int duplicate(int fd, bool closeOnExec = false);
	/**
	 * Duplicates a file descriptor.
	 * @param fd file descriptor to duplicate
	 * @param newFd new file descriptor's recommended value
	 * @param closeOnExec true to set the close-on-exec descriptor flag on the
	 * new file descriptor, false otherwise.
	 * @return new file descriptor's value
	 */
	static int duplicate(int fd, int newFd, bool closeOnExec = false);
	//-----------------------------------------------------------------
	/**
	 * Returns the file descriptor flags.
	 * @param fd file descriptor
	 * @return descriptor flags
	 */
	static int getDescriptorFlag(int fd);
	/**
	 * Sets (overwrites) the file descriptor flags.
	 * @param fd file descriptor
	 * @param flag new descriptor flags
	 */
	static void setDescriptorFlag(int fd, int flag);
	/**
	 * Returns the file status flag.
	 * @param fd file descriptor
	 * @return status flags
	 */
	static int getStatusFlag(int fd);
	/**
	 * Sets (overwrites) the file status flags.
	 * @param fd file descriptor
	 * @param flag new status flags
	 */
	static void setStatusFlag(int fd, int flag);
	//-----------------------------------------------------------------
	/**
	 * Advisory record locking: acquires or releases record locks.
	 * @param fd file descriptor
	 * @param type record lock parameters
	 * @param block true for blocking operation, false for non-blocking
	 * @return true on success, false on temporary error (the operation was
	 * prohibited or interrupted).
	 */
	static bool setLock(int fd, struct flock &type, bool block);
	/**
	 * Advisory record locking: tests existence of record locks.
	 * @param fd file descriptor
	 * @param type value-result argument for passing on the parameters and
	 * storing the results.
	 */
	static void testLock(int fd, struct flock &type);
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_FCNTL_H_ */
