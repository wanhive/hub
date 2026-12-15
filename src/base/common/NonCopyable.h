/**
 * @file NonCopyable.h
 *
 * Non-copyable class
 *
 *
 * Copyright (C) 2022 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_COMMON_NONCOPYABLE_H_
#define WH_BASE_COMMON_NONCOPYABLE_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief A class that cannot be copied or moved
 * @details This class, along with its subclasses, cannot be copied, moved, or
 * assigned to another instance.
 */
class NonCopyable {
protected:
	constexpr NonCopyable() noexcept = default;
	~NonCopyable() = default;
	NonCopyable(const NonCopyable&) = delete;
	NonCopyable(NonCopyable&&) = delete;
	NonCopyable& operator=(const NonCopyable&) = delete;
	NonCopyable& operator=(NonCopyable&&) = delete;
};

} /* namespace wanhive */

#endif /* WH_BASE_COMMON_NONCOPYABLE_H_ */
