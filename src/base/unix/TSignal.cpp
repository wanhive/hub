/*
 * TSignal.cpp
 *
 * Signal handling for posix threads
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

#include "TSignal.h"
#include "SystemException.h"
#include "../common/Exception.h"
#include <cerrno>

namespace wanhive {

void TSignal::setMask(int how, const SignalSet &ss) {
	mask(how, ss.mask(), nullptr);
}
void TSignal::setMask(int how, const SignalSet &ss, SignalSet &old) {
	mask(how, ss.mask(), old.mask());
}

void TSignal::getMask(SignalSet &ss) {
	mask(0, nullptr, ss.mask());
}

void TSignal::mask(int how, const sigset_t *set, sigset_t *old) {
	auto rc = ::pthread_sigmask(how, set, old);
	if (rc == 0) {
		return;
	} else {
		throw SystemException(rc);
	}
}

void TSignal::raise(int signum) {
	raise(::pthread_self(), signum);
}

void TSignal::raise(pthread_t threadId, int signum) {
	auto rc = ::pthread_kill(threadId, signum);
	if (rc == 0) {
		return;
	} else {
		throw SystemException(rc);
	}
}

int TSignal::suspend(const SignalSet &ss) {
	return suspend(ss.mask());
}

int TSignal::suspend(const sigset_t *set) {
	if (!set) {
		throw Exception(EX_ARGUMENT);
	} else {
		int signum = 0;
		auto rc = ::sigwait(set, &signum);
		if (rc == 0) {
			return signum;
		} else {
			throw SystemException(rc);
		}
	}
}

void TSignal::queue(pthread_t threadId, int signum, const sigval value) {
	auto rc = ::pthread_sigqueue(threadId, signum, value);
	if (rc == 0) {
		return;
	} else {
		throw SystemException(rc);
	}
}

} /* namespace wanhive */
