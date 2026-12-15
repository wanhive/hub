/*
 * PSession.cpp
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

#include "PSession.h"
#include "SystemException.h"
#include <termios.h>
#include <unistd.h>

namespace wanhive {

pid_t PSession::create() {
	auto ret = ::setsid();
	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

pid_t PSession::get() noexcept {
	return ::getsid(0);
}

pid_t PSession::get(pid_t pid) {
	auto ret = ::getsid(pid);
	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

pid_t PSession::getForegroundGroup(int fd) {
	auto ret = ::tcgetpgrp(fd);
	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

void PSession::setForegroundGroup(int fd, pid_t groupId) {
	auto ret = ::tcsetpgrp(fd, groupId);
	if (ret == -1) {
		throw SystemException();
	} else {
		return;
	}
}

pid_t PSession::getLeader(int fd) {
	auto ret = tcgetsid(fd);
	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

} /* namespace wanhive */
