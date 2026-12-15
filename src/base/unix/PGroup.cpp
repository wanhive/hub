/*
 * PGroup.cpp
 *
 * Job control: process group management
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

#include "PGroup.h"
#include "SystemException.h"

namespace wanhive {

pid_t PGroup::get() noexcept {
	return ::getpgid(0);
}

pid_t PGroup::get(pid_t processId) {
	auto ret = ::getpgid(processId);
	if (ret == -1) {
		throw SystemException();
	} else {
		return ret;
	}
}

void PGroup::set() {
	set(0, 0);
}

void PGroup::set(pid_t groupId) {
	set(0, groupId);
}

void PGroup::set(pid_t processId, pid_t groupId) {
	auto ret = ::setpgid(processId, groupId);
	if (ret == -1) {
		throw SystemException();
	} else {
		return;
	}
}

} /* namespace wanhive */
