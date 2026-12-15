/**
 * @file Beacon.h
 *
 * Beacon Hub
 *
 *
 * Copyright (C) 2026 Wanhive Systems Private Limited (info@wanhive.com)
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

#ifndef WH_EDGE_BEACON_H_
#define WH_EDGE_BEACON_H_
#include "Gadget.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Beacon Hub
 * @details Continuously sends time-stamped messages at regular intervals for
 * end-to-end and group communication.
 */
class Beacon: public Gadget {
public:
	/**
	 * Constructor: creates a new beacon hub.
	 * @param uid unique identifier
	 * @param path configuration file's path
	 */
	Beacon(unsigned long long uid, const char *path = nullptr) noexcept;
	/**
	 * Destructor
	 */
	~Beacon();
protected:
	/**
	 * Gets the transmission channel (session/topic) identifier.
	 * @return channel identifier
	 */
	unsigned int channel() const noexcept;
	//-----------------------------------------------------------------
	void configure(void *arg) override;
	void restore() noexcept override;
	//-----------------------------------------------------------------
private:
	//-----------------------------------------------------------------
	void onAlarm(unsigned long long uid, unsigned long long ticks) noexcept
			override;
	bool answer(Message *message) noexcept override;
	//-----------------------------------------------------------------
	bool transmit() noexcept;
	void setup();
	void clear() noexcept;
private:
	struct {
		unsigned int channel;
	} ctx;
};

} /* namespace wanhive */

#endif /* WH_EDGE_BEACON_H_ */
