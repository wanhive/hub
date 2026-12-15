/**
 * @file Thread.h
 *
 * Lightweight thread implementation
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

#ifndef WH_BASE_THREAD_H_
#define WH_BASE_THREAD_H_
#include "unix/PThread.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Lightweight thread implementation
 * Thread safe at class level
 */
class Thread: private PThread {
public:
	/**
	 * Constructor: creates and executes a posix thread.
	 * @param task executable task
	 * @param arg additional argument
	 */
	Thread(Task &task, void *arg = nullptr);
	/**
	 * Destructor
	 */
	~Thread();
	using PThread::join;
	using PThread::getStatus;
	using PThread::setStatus;
};

} /* namespace wanhive */

#endif /* WH_BASE_THREAD_H_ */
