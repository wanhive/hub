/**
 * @file Event.h
 *
 * Events counter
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

#ifndef WH_HUB_EVENT_H_
#define WH_HUB_EVENT_H_
#include "../reactor/Watcher.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Events Watcher
 * @details Abstraction of Linux's event notification mechanism (eventfd(2)).
 */
class Event final: public Watcher {
public:
	/**
	 * Constructor: creates a new events counter.
	 * @param semaphore true for semaphore-like semantics, false otherwise
	 * @param blocking true for blocking IO, false for non-blocking IO (default)
	 */
	Event(bool semaphore, bool blocking = false);
	/**
	 * Destructor
	 */
	~Event();
	//-----------------------------------------------------------------
	void start() override;
	void stop() noexcept override;
	bool callback(void *arg) noexcept override;
	bool publish(void *arg) noexcept override;
	//-----------------------------------------------------------------
	/**
	 * Reads the events count. If semaphore semantics is active then each call
	 * decrements the counter by 1 (reads one single event), otherwise the
	 * counter is reset (reads all events).
	 * @param count stores the events count
	 * @return bytes read (8 bytes) on success, 0 if non-blocking mode is on and
	 * the call would block, -1 if the file descriptor is closed.
	 */
	ssize_t read(unsigned long long &count);
	/**
	 * Adds an 8-byte integer value to the counter.
	 * @param count value to add
	 * @return bytes written (8 bytes) on success, 0 if non-blocking mode is on
	 * and the call would block.
	 */
	ssize_t write(unsigned long long count);
};

} /* namespace wanhive */

#endif /* WH_HUB_EVENT_H_ */
