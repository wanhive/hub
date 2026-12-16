/*
 * PThread.cpp
 *
 * Posix thread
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

#include "PThread.h"
#include "SystemException.h"
#include "../common/Exception.h"

namespace wanhive {

PThread::PThread(Task &task, void *arg, bool detached) :
		tid { self() }, task { task }, arg { arg }, joined { false }, detached {
				detached } {
	start();
}

PThread::~PThread() {
	if (!detached && !joined) {
		::pthread_join(tid, nullptr);
	}
}

void* PThread::join() {
	if (detached || joined) {
		throw Exception(EX_OPERATION);
	} else {
		void *ret;
		auto status = ::pthread_join(tid, &ret);
		if (status == 0) {
			joined = true;
			return ret;
		} else {
			throw SystemException(status);
		}
	}
}

void PThread::exit(void *arg) {
	::pthread_exit(arg);
}

int PThread::getStatus() const noexcept {
	return task.getStatus();
}

void PThread::setStatus(int status) noexcept {
	task.setStatus(status);
}

pthread_t PThread::getId() const noexcept {
	return tid;
}

pthread_t PThread::self() noexcept {
	return ::pthread_self();
}

bool PThread::equal(pthread_t t1, pthread_t t2) noexcept {
	return (::pthread_equal(t1, t2) != 0);
}

void PThread::start() {
	pthread_attr_t attr;
	auto rc = ::pthread_attr_init(&attr);
	if (rc != 0) {
		throw SystemException(rc);
	}

	if (detached) {
		rc = ::pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
		if (rc != 0) {
			::pthread_attr_destroy(&attr);
			throw SystemException(rc);
		}
	}

	rc = ::pthread_create(&tid, &attr, PThread::routine, this);
	::pthread_attr_destroy(&attr);
	if (rc != 0) {
		throw SystemException(rc);
	}
}

void PThread::run(void *arg) noexcept {
	::pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, nullptr);
	task.run(arg);
}

void* PThread::routine(void *arg) {
	PThread *th = static_cast<PThread*>(arg);
	th->run(th->arg);
	return nullptr;
}

} /* namespace wanhive */
