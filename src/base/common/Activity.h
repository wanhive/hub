/**
 * @file Activity.h
 *
 * Base class for activities
 *
 *
 * Copyright (C) 2025 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_COMMON_ACTIVITY_H_
#define WH_BASE_COMMON_ACTIVITY_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Base class for activities
 */
class Activity {
public:
	/**
	 * Virtual destructor.
	 */
	virtual ~Activity() = default;
	/**
	 * Checks the ability to carry on with an activity.
	 * @return true if possible, false otherwise
	 */
	virtual bool doable() const noexcept = 0;
	/**
	 * Conducts an activity.
	 * @param arg additional argument
	 */
	virtual void act(void *arg) noexcept = 0;
	/**
	 * Puts a stop or end to an activity.
	 */
	virtual void cease() noexcept = 0;
};

} /* namespace wanhive */

#endif /* WH_BASE_COMMON_ACTIVITY_H_ */
