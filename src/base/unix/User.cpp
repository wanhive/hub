/*
 * User.cpp
 *
 * User ID management of the calling process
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

#include "User.h"
#include "SystemException.h"
#include <unistd.h>

namespace wanhive {

uid_t User::getReal() noexcept {
	return ::getuid();
}

uid_t User::getEffective() noexcept {
	return ::geteuid();
}

void User::set(uid_t uid) {
	if (::setuid(uid) == -1) {
		throw SystemException();
	}
}

void User::set(uid_t real, uid_t effective) {
	if (::setreuid(real, effective) == -1) {
		throw SystemException();
	}
}

void User::setEffective(uid_t uid) {
	if (::seteuid(uid) == -1) {
		throw SystemException();
	}
}

} /* namespace wanhive */
