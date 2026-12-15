/*
 * Group.cpp
 *
 * Group ID management of the calling process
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

#include "Group.h"
#include "SystemException.h"
#include "../common/defines.h"
#include <unistd.h>

namespace wanhive {

gid_t Group::getReal() noexcept {
	return ::getgid();
}

gid_t Group::getEffective() noexcept {
	return ::getegid();
}

void Group::set(gid_t gid) {
	if (::setgid(gid) == -1) {
		throw SystemException();
	}
}

void Group::set(gid_t real, gid_t effective) {
	if (::setregid(real, effective) == -1) {
		throw SystemException();
	}
}

void Group::setEffective(gid_t gid) {
	if (::setegid(gid) == -1) {
		throw SystemException();
	}
}

} /* namespace wanhive */
