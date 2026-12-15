/**
 * @file BaseException.h
 *
 * Base class for exceptions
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

#ifndef WH_BASE_COMMON_BASEEXCEPTION_H_
#define WH_BASE_COMMON_BASEEXCEPTION_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Base class for exceptions
 */
class BaseException {
public:
	/**
	 * Virtual destructor
	 */
	virtual ~BaseException() = default;
	/**
	 * Returns a string that describes the error/exception.
	 * @return error description string
	 */
	virtual const char* what() const noexcept = 0;
	/**
	 * Returns an error code.
	 * @return error code
	 */
	virtual int errorCode() const noexcept = 0;
};

} /* namespace wanhive */

#endif /* WH_BASE_COMMON_BASEEXCEPTION_H_ */
