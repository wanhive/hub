/**
 * @file Task.h
 *
 * Base class for tasks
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

#ifndef WH_BASE_COMMON_TASK_H_
#define WH_BASE_COMMON_TASK_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Base class for tasks
 */
class Task {
public:
	/**
	 * Virtual destructor.
	 */
	virtual ~Task() = default;
	/**
	 * Executes a task.
	 * @param arg additional argument
	 */
	virtual void run(void *arg) noexcept = 0;
	/**
	 * Returns status code.
	 * @return the status code
	 */
	virtual int getStatus() const noexcept = 0;
	/**
	 * Sets a new status code.
	 * @param status the new status
	 */
	virtual void setStatus(int status) noexcept = 0;
};

} /* namespace wanhive */

#endif /* WH_BASE_COMMON_TASK_H_ */
