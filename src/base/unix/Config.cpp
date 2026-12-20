/*
 * Config.cpp
 *
 * Runtime configuration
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

#include "Config.h"
#include "SystemException.h"
#include "../common/Exception.h"
#include <unistd.h>
#include <cerrno>

namespace wanhive {

long Config::system(int name) {
	errno = 0;
	auto ret = ::sysconf(name);
	if (ret == -1 && errno != 0) {
		throw SystemException();
	} else {
		return ret;
	}
}

long Config::path(int fd, int name) {
	errno = 0;
	auto ret = ::fpathconf(fd, name);
	if (ret == -1 && errno != 0) {
		throw SystemException();
	} else {
		return ret;
	}
}

long Config::path(const char *path, int name) {
	if (path == nullptr) {
		throw Exception(EX_ARGUMENT);
	} else {
		errno = 0;
		auto ret = ::pathconf(path, name);
		if (ret == -1 && errno != 0) {
			throw SystemException();
		} else {
			return ret;
		}
	}
}

} /* namespace wanhive */
