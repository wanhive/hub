/**
 * @file FlowControl.h
 *
 * Message flow control
 *
 *
 * Copyright (C) 2021 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_UTIL_FLOWCONTROL_H_
#define WH_UTIL_FLOWCONTROL_H_
#include <cstdint>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Message flow control
 */
class FlowControl {
public:
	/**
	 * Constructor: zero-initializes all the fields.
	 */
	FlowControl() noexcept;
	/**
	 * Destructor
	 */
	~FlowControl();
	//-----------------------------------------------------------------
	/**
	 * Returns the current sequence number.
	 * @return sequence number
	 */
	uint16_t getSequenceNumber() const noexcept;
	/**
	 * Generates and returns a new sequence number.
	 * @return next sequence number
	 */
	uint16_t nextSequenceNumber() noexcept;
	/**
	 * Sets a new sequence number.
	 * @param sequenceNumber sequence number's value
	 */
	void setSequenceNumber(uint16_t sequenceNumber) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Returns the current session identifier.
	 * @return session identifier
	 */
	uint8_t getSession() const noexcept;
	/**
	 * Sets a new session identifier.
	 * @param session session identifier's value
	 */
	void setSession(uint8_t session) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Returns the current source identifier.
	 * @return source identifier
	 */
	uint64_t getSource() const noexcept;
	/**
	 * Sets a new source identifier.
	 * @param source new source identifier's value
	 */
	void setSource(uint64_t source) noexcept;
private:
	uint64_t source { };
	uint16_t sequenceNumber { };
	uint8_t session { };
};

} /* namespace wanhive */

#endif /* WH_UTIL_FLOWCONTROL_H_ */
