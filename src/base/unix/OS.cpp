/*
 * OS.cpp
 *
 * System information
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

#include "OS.h"
#include "SystemException.h"
#include <unistd.h>

namespace wanhive {

OS::OS() {
	init();
}

OS::~OS() {

}

const char* OS::name() const noexcept {
	return _name.sysname;
}

const char* OS::node() const noexcept {
	return _name.nodename;
}

const char* OS::release() const noexcept {
	return _name.release;
}

const char* OS::version() const noexcept {
	return _name.version;
}

const char* OS::machine() const noexcept {
	return _name.machine;
}

const char* OS::host() const noexcept {
	return _host;
}

void OS::init() {
	if (::uname(&_name) == -1 || ::gethostname(_host, sizeof(_host)) == -1) {
		throw SystemException();
	}
}

} /* namespace wanhive */
