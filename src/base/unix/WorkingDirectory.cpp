/*
 * WorkingDirectory.cpp
 *
 * Working directory management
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

#include "WorkingDirectory.h"
#include "SystemException.h"
#include "../common/Exception.h"
#include <unistd.h>

namespace wanhive {

void WorkingDirectory::set(const char *path) {
	if (!path) {
		throw Exception(EX_ARGUMENT);
	} else if (::chdir(path) == -1) {
		throw SystemException();
	} else {
		return;
	}
}

void WorkingDirectory::set(int fd) {
	if (::fchdir(fd) == -1) {
		throw SystemException();
	} else {
		return;
	}
}

char* WorkingDirectory::get(char *buffer, size_t size) {
	auto cwd = ::getcwd(buffer, size);
	if (cwd) {
		return cwd;
	} else {
		throw SystemException();
	}
}

} /* namespace wanhive */
