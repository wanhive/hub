/*
 * PSignal.cpp
 *
 * Signal handling for processes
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

#include "PSignal.h"
#include "SystemException.h"
#include "../common/Exception.h"
#include <cerrno>
#include <unistd.h>

namespace wanhive {

void PSignal::raise(int signum) {
	raise(::getpid(), signum);
}

void PSignal::raise(pid_t pid, int signum) {
	if (::kill(pid, signum) == -1) {
		throw SystemException();
	} else {
		return;
	}
}

unsigned int PSignal::alarm(unsigned int seconds) noexcept {
	return ::alarm(seconds);
}

void PSignal::pause() noexcept {
	::pause();
}

void PSignal::setMask(int how, const SignalSet &ss) {
	mask(how, ss.mask(), nullptr);
}

void PSignal::setMask(int how, const SignalSet &ss, SignalSet &old) {
	mask(how, ss.mask(), old.mask());
}

void PSignal::getMask(SignalSet &ss) {
	mask(0, nullptr, ss.mask());
}

void PSignal::mask(int how, const sigset_t *set, sigset_t *old) {
	if (::sigprocmask(how, set, old) == -1) {
		throw SystemException();
	}
}

void PSignal::pending(SignalSet &ss) {
	pending(ss.mask());
}

void PSignal::pending(sigset_t *set) {
	if (!set) {
		throw Exception(EX_ARGUMENT);
	} else if (::sigpending(set) == -1) {
		throw SystemException();
	} else {
		return;
	}
}

void PSignal::suspend(const SignalSet &ss) {
	suspend(ss.mask());
}

void PSignal::suspend(const sigset_t *set) {
	if (!set) {
		throw Exception(EX_ARGUMENT);
	} else if (::sigsuspend(set) == -1 && errno != EINTR) {
		throw SystemException();
	} else {
		return;
	}
}

void PSignal::queue(pid_t pid, int signum, const sigval value) {
	if (::sigqueue(pid, signum, value) == -1) {
		throw SystemException();
	} else {
		return;
	}
}

} /* namespace wanhive */
