/*
 * CryptoUtils.cpp
 *
 * OpenSSL initializer and error handler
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

#include "CryptoUtils.h"
#include <openssl/err.h>

namespace wanhive {

class CryptoUtils::initializer {
public:
	initializer() noexcept {

	}

	~initializer() {

	}
};

const CryptoUtils::initializer CryptoUtils::_init;

unsigned long CryptoUtils::getError() noexcept {
	return ERR_get_error();
}

void CryptoUtils::getErrorMessage(char *buffer, unsigned int length) noexcept {
	getErrorMessage(getError(), buffer, length);
}

void CryptoUtils::getErrorMessage(unsigned long error, char *buffer,
		unsigned int length) noexcept {
	if (buffer && length) {
		ERR_error_string_n(error, buffer, length);
	}
}

void CryptoUtils::clearErrors() noexcept {
	ERR_clear_error();
}

} /* namespace wanhive */
