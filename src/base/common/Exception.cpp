/*
 * Exception.cpp
 *
 * Application generated exceptions
 *
 *
 * Copyright (C) 2018 Amit Kumar (amitkriit@gmail.com)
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

#include "Exception.h"

namespace {

const char *exceptionMessages[] = { "NULL reference", "Invalid index",
		"Invalid argument(s)", "Invalid memory operation",
		"Container underflow", "Container overflow", "Invalid range",
		"Invalid operation", "Invalid state", "Resource unavailable",
		"Security violation" };

}  // namespace

namespace wanhive {

Exception::Exception(ExceptionType type) noexcept {
	this->type = type;
}

Exception::~Exception() {

}

const char* Exception::what() const noexcept {
	return exceptionMessages[type];
}

int Exception::errorCode() const noexcept {
	return this->type;
}

} /* namespace wanhive */
