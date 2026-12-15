/**
 * @file Interrupt.h
 *
 * Signal watcher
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

#ifndef WH_HUB_INTERRUPT_H_
#define WH_HUB_INTERRUPT_H_
#include "../reactor/Watcher.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Signal Watcher
 * @details Abstraction of Linux's signalfd(2) mechanism.
 */
class Interrupt final: public Watcher {
public:
	/**
	 * Constructor: creates a signal watcher.
	 * @param blocking true for blocking IO, false for non-blocking IO (default)
	 */
	Interrupt(bool blocking = false);
	/**
	 * Destructor
	 */
	~Interrupt();
	//-----------------------------------------------------------------
	void start() override;
	void stop() noexcept override;
	bool callback(void *arg) noexcept override;
	bool publish(void *arg) noexcept override;
	//-----------------------------------------------------------------
	/**
	 * Reads a pending signal.
	 * @param signum signal's number
	 * @return bytes read on success, 0 if non-blocking mode is on and the call
	 * would block, -1 if the file descriptor is closed.
	 */
	ssize_t read(int &signum);
private:
	void create(bool blocking);
};

} /* namespace wanhive */

#endif /* WH_HUB_INTERRUPT_H_ */
