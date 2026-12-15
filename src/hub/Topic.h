/**
 * @file Topic.h
 *
 * Topic subscriptions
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

#ifndef WH_HUB_TOPIC_H_
#define WH_HUB_TOPIC_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Topic Subscriptions
 * @details Manages existing subscriptions efficiently.
 */
class Topic {
public:
	/**
	 * Constructor: clears all subscriptions.
	 */
	Topic() noexcept;
	/**
	 * Destructor
	 */
	~Topic();
	//-----------------------------------------------------------------
	/**
	 * Adds a subscription to a specific topic.
	 * @param id topic identifier
	 * @return true on success, false on error (invalid topic)
	 */
	bool set(unsigned int id) noexcept;
	/**
	 * Clears the subscription for a specific topic.
	 * @param id topic identifier
	 */
	void clear(unsigned int id) noexcept;
	/**
	 * Checks if a subscription exists for a specific topic.
	 * @param id topic identifier
	 * @return true if subscribed, false otherwise
	 */
	bool test(unsigned int id) const noexcept;
	/**
	 * Returns the total number of subscribed topics.
	 * @return subscription count
	 */
	unsigned int count() const noexcept;
public:
	/*! Maximum number of topics */
	static constexpr unsigned int COUNT = 256;
	/*! Minimum topic identifier */
	static constexpr unsigned int MIN_ID = 0;
	/*! Maximum topic identifier */
	static constexpr unsigned int MAX_ID = 255;
private:
	unsigned int _count { };
	unsigned char bits[(COUNT + 7) / 8] { };
};

} /* namespace wanhive */

#endif /* WH_HUB_TOPIC_H_ */
