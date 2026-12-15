/**
 * @file Logic.h
 *
 * Digital logic watcher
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

#ifndef WH_HUB_LOGIC_H_
#define WH_HUB_LOGIC_H_
#include "../reactor/Watcher.h"

/*! @namespace wanhive */
namespace wanhive {
//-----------------------------------------------------------------
/**
 * Digital logic transitions
 */
enum class LogicEdge {
	RISING, /**< Rising edge */
	FALLING,/**< Falling edge */
	NONE /**< Neither */
};

/**
 * Digital logic data structure
 */
struct LogicEvent {
	/*! Transition type */
	LogicEdge type { LogicEdge::NONE };
	/*! Time stamp */
	unsigned long long timestamp { 0 };
};
//-----------------------------------------------------------------
/**
 * @brief Digital Logic Watcher
 * @details Base class for digital logic monitoring applications.
 */
class Logic: public Watcher {
public:
	/**
	 * Constructor
	 */
	Logic() noexcept;
	/**
	 * Destructor
	 */
	~Logic();
	//-----------------------------------------------------------------
	void start() override;
	void stop() noexcept override;
	bool callback(void *arg) noexcept override;
	bool publish(void *arg) noexcept override;
	//-----------------------------------------------------------------
	/**
	 * Reports a change of state.
	 * @param event stores the event
	 * @return bytes read on success, 0 on non-fatal error, -1 on fatal error
	 */
	virtual ssize_t report(LogicEvent &event);
};

} /* namespace wanhive */

#endif /* WH_HUB_LOGIC_H_ */
