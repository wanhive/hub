/*
 * Process.cpp
 *
 * Process management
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

#include "Process.h"
#include "SystemException.h"
#include "../common/Exception.h"
#include <cerrno>
#include <cstdlib>
#include <unistd.h>

namespace wanhive {

bool Process::atExit(void (*function)(void)) noexcept {
	if (function) {
		return ::atexit(function) == 0;
	} else {
		return false;
	}
}

pid_t Process::self() noexcept {
	return ::getpid();
}

pid_t Process::parent() noexcept {
	return ::getppid();
}

pid_t Process::fork() {
	auto pid = ::fork();
	if (pid == -1) {
		throw SystemException();
	} else {
		return pid;
	}
}

pid_t Process::wait(pid_t pid, int options, int *status) noexcept {
	return ::waitpid(pid, status, options);
}

void Process::execute(const char *name, char *const argv[], bool search) {
	if (!name || !argv) {
		throw Exception(EX_ARGUMENT);
	} else if (search) {
		::execvp(name, argv);
		throw SystemException();
	} else {
		::execv(name, argv);
		throw SystemException();
	}
}

void Process::execute(const char *name, char *const argv[], char *const envp[],
		bool search) {
	if (!name || !argv) {
		throw Exception(EX_ARGUMENT);
	} else if (search) {
		::execvpe(name, argv, envp);
		throw SystemException();
	} else {
		::execve(name, argv, envp);
		throw SystemException();
	}
}

void Process::execute(int fd, char *const argv[], char *const envp[]) {
	if (!argv) {
		throw Exception(EX_ARGUMENT);
	} else {
		::fexecve(fd, argv, envp);
		throw SystemException();
	}
}

clock_t Process::time(tms *buf) {
	auto ret = ::times(buf);
	if (ret == (clock_t) -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

void Process::getLimit(int resource, rlimit *limit) {
	if (!limit) {
		throw Exception(EX_ARGUMENT);
	} else if (::getrlimit(resource, limit) != 0) {
		throw SystemException();
	} else {
		return;
	}
}

void Process::setLimit(int resource, const rlimit *limit) {
	if (!limit) {
		throw Exception(EX_ARGUMENT);
	} else if (::setrlimit(resource, limit) != 0) {
		throw SystemException();
	} else {
		return;
	}
}

int Process::getPriority(int which, id_t id) {
	errno = 0;
	auto ret = ::getpriority(which, id);
	if (ret == -1 && errno != 0) {
		throw SystemException();
	} else {
		return ret;
	}
}

void Process::setPriority(int which, id_t id, int value) {
	if (::setpriority(which, id, value) == -1) {
		throw SystemException();
	} else {
		return;
	}
}

} /* namespace wanhive */
