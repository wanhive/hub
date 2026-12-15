/**
 * @file CryptoUtils.h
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

#ifndef WH_BASE_SECURITY_CRYPTOUTILS_H_
#define WH_BASE_SECURITY_CRYPTOUTILS_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * OpenSSL initializer and error handler
 */
class CryptoUtils {
public:
	/**
	 * Consumes the most recent error and returns it.
	 * @return error code
	 */
	static unsigned long getError() noexcept;
	/**
	 * Describes the most recent error.
	 * @param buffer stores error's description
	 * @param length buffer's size in bytes
	 */
	static void getErrorMessage(char *buffer, unsigned int length) noexcept;
	/**
	 * Describes an error code.
	 * @param error error code
	 * @param buffer stores error's description
	 * @param length buffer's size in bytes
	 */
	static void getErrorMessage(unsigned long error, char *buffer,
			unsigned int length) noexcept;
	/**
	 * Clears the error queue.
	 */
	static void clearErrors() noexcept;
private:
	class initializer;
	static const initializer _init;
};

} /* namespace wanhive */

#endif /* WH_BASE_SECURITY_CRYPTOUTILS_H_ */
