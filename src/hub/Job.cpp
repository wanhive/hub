/*
 * Job.cpp
 *
 * Asynchronous task
 *
 *
 * Copyright (C) 2025 Amit Kumar (amitkriit@gmail.com)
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

#include "Job.h"
#include "../base/common/Exception.h"
#include <cstdlib>

namespace wanhive {

Job::Runner::Runner(Activity &action) noexcept :
		action { action } {

}

Job::Runner::~Runner() {

}

void Job::Runner::run(void *arg) noexcept {
	action.act(arg);
}

int Job::Runner::getStatus() const noexcept {
	return 0;
}

void Job::Runner::setStatus(int status) noexcept {
}

}  // namespace wanhive

namespace wanhive {

Job::Job() noexcept :
		runner { *this } {

}

Job::~Job() {
	if (thread) {
		abort();
	}
}

bool Job::start(void *arg) {
	try {
		if (!doable()) {
			return false;
		} else if (!thread) {
			thread = new Thread(runner, arg);
			return true;
		} else {
			throw Exception(EX_STATE);
		}
	} catch (const BaseException &e) {
		throw;
	} catch (...) {
		throw Exception(EX_MEMORY);
	}
}

void Job::stop() {
	if (thread) {
		thread->join();
		delete thread;
		thread = nullptr;
	}

	cease();
}

bool Job::doable() const noexcept {
	return false;
}

void Job::act(void *arg) noexcept {

}

void Job::cease() noexcept {

}

} /* namespace wanhive */
