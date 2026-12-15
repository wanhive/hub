/*
 * Environment.cpp
 *
 * Environment variables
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

#include "Environment.h"
#include "SystemException.h"
#include "../common/Exception.h"
#include <cstdlib>

extern char **environ;

namespace wanhive {

char** Environment::get() noexcept {
	return environ;
}

const char* Environment::get(const char *name) noexcept {
	if (name) {
		return ::getenv(name);
	} else {
		return nullptr;
	}
}

void Environment::put(char *string) {
	if (!string) {
		throw Exception(EX_ARGUMENT);
	} else if (::putenv(string) != 0) {
		throw SystemException();
	} else {
		return;
	}
}

void Environment::set(const char *name, const char *value, bool replace) {
	if (!name || !value) {
		throw Exception(EX_ARGUMENT);
	} else if (::setenv(name, value, (replace ? 1 : 0)) != 0) {
		throw SystemException();
	} else {
		return;
	}
}

void Environment::unset(const char *name) {
	if (!name) {
		throw Exception(EX_ARGUMENT);
	} else if (::unsetenv(name) != 0) {
		throw SystemException();
	} else {
		return;
	}
}

} /* namespace wanhive */
