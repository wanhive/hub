/*
 * NetworkAddressException.cpp
 *
 * Exceptions/errors generated during network address translation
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

#include "NetworkAddressException.h"
#include <netdb.h>

namespace wanhive {

NetworkAddressException::NetworkAddressException(int type) noexcept :
		error { type } {

}

NetworkAddressException::~NetworkAddressException() {

}

const char* NetworkAddressException::what() const noexcept {
	return ::gai_strerror(error);
}

int NetworkAddressException::errorCode() const noexcept {
	return this->error;
}

} /* namespace wanhive */
