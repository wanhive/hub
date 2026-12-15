/*
 * Fcntl.cpp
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

#include "Fcntl.h"
#include "SystemException.h"
#include <cerrno>

namespace wanhive {

int Fcntl::duplicate(int fd, bool closeOnExec) {
	return duplicate(fd, 0, closeOnExec);
}

int Fcntl::duplicate(int fd, int newFd, bool closeOnExec) {
	int cmd = closeOnExec ? F_DUPFD_CLOEXEC : F_DUPFD;
	auto ret = ::fcntl(fd, cmd, newFd);
	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

int Fcntl::getDescriptorFlag(int fd) {
	auto ret = ::fcntl(fd, F_GETFD);

	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

void Fcntl::setDescriptorFlag(int fd, int flag) {
	auto ret = ::fcntl(fd, F_SETFD, flag);

	if (ret == -1) {
		throw SystemException();
	} else {
		return;
	}
}

int Fcntl::getStatusFlag(int fd) {
	auto ret = ::fcntl(fd, F_GETFL);

	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

void Fcntl::setStatusFlag(int fd, int flag) {
	auto ret = ::fcntl(fd, F_SETFL, flag);

	if (ret == -1) {
		throw SystemException();
	} else {
		return;
	}
}

bool Fcntl::setLock(int fd, struct flock &type, bool block) {
	int cmd = block ? F_SETLKW : F_SETLK;

	auto ret = ::fcntl(fd, cmd, &type);

	if (ret == 0) {
		return true;
	} else if (errno == EACCES || errno == EAGAIN || errno == EINTR) {
		return false;
	} else {
		throw SystemException();
	}
}

void Fcntl::testLock(int fd, struct flock &type) {
	auto ret = ::fcntl(fd, F_GETLK, &type);

	if (ret == 0) {
		return;
	} else {
		throw SystemException();
	}
}

} /* namespace wanhive */
