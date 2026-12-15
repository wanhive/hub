/**
 * @file Handler.h
 *
 * Generic handler interface
 *
 *
 * Copyright (C) 2019 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_REACTOR_HANDLER_H_
#define WH_REACTOR_HANDLER_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Handler interface
 * @tparam T data type
 */
template<typename T> class Handler {
public:
	/**
	 * Virtual destructor.
	 */
	virtual ~Handler() = default;
	/**
	 * Processes an object.
	 * @param t object to process
	 * @return true on success, false otherwise
	 */
	virtual bool handle(T *t) noexcept = 0;
};

} /* namespace wanhive */

#endif /* WH_REACTOR_HANDLER_H_ */
