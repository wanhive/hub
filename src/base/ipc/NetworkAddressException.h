/**
 * @file NetworkAddressException.h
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

#ifndef WH_BASE_IPC_NETWORKADDRESSEXCEPTION_H_
#define WH_BASE_IPC_NETWORKADDRESSEXCEPTION_H_
#include "../common/BaseException.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Exceptions generated during network address translation
 */
class NetworkAddressException final: public BaseException {
public:
	/**
	 * Constructor: assigns an error code.
	 * @param type error code
	 */
	NetworkAddressException(int type) noexcept;
	/**
	 * Destructor
	 */
	~NetworkAddressException();
	const char* what() const noexcept override;
	int errorCode() const noexcept override;
private:
	int error;
};

} /* namespace wanhive */

#endif /* WH_BASE_IPC_NETWORKADDRESSEXCEPTION_H_ */
