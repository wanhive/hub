/**
 * @file MessageControl.h
 *
 * Message's flow control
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

#ifndef WH_UTIL_MESSAGECONTROL_H_
#define WH_UTIL_MESSAGECONTROL_H_
#include <cstdint>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Message flow control
 */
class MessageControl {
public:
	/**
	 * Default constructor: sets all fields to zero.
	 */
	MessageControl() noexcept;
	/**
	 * Constructor: populates the flow control data.
	 * @param length length's value
	 * @param sequenceNumber sequence number's value
	 * @param session session identifier's value
	 */
	MessageControl(uint16_t length, uint16_t sequenceNumber,
			uint8_t session) noexcept;
	/**
	 * Constructor: reads the serialized flow control data.
	 * @param data serialized flow control data
	 */
	MessageControl(const unsigned char *data) noexcept;
	/**
	 * Destructor
	 */
	~MessageControl();
	//-----------------------------------------------------------------
	/**
	 * Returns the length.
	 * @return length
	 */
	uint16_t getLength() const noexcept;
	/**
	 * Sets a new length.
	 * @param length new length
	 */
	void setLength(uint16_t length) noexcept;
	/**
	 * Returns the sequence number.
	 * @return sequence number
	 */
	uint16_t getSequenceNumber() const noexcept;
	/**
	 * Sets a new sequence number.
	 * @param sequenceNumber new sequence number
	 */
	void setSequenceNumber(uint16_t sequenceNumber) noexcept;
	/**
	 * Returns the session identifier.
	 * @return session identifier
	 */
	uint8_t getSession() const noexcept;
	/**
	 * Sets a new session identifier.
	 * @param session new session identifier
	 */
	void setSession(uint8_t session) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Returns length, sequence-number, and session values.
	 * @param length stores length's value
	 * @param sequenceNumber stores sequence number's value
	 * @param session stores session identifier's value
	 */
	void get(uint16_t &length, uint16_t &sequenceNumber,
			uint8_t &session) const noexcept;
	/**
	 * Sets new length, sequence-number, and session values.
	 * @param length new length
	 * @param sequenceNumber new sequence number
	 * @param session new session identifier
	 */
	void set(uint16_t length, uint16_t sequenceNumber, uint8_t session) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Establishes equality on the basis of session.
	 * @param session reference session
	 * @return true if equal, false otherwise
	 */
	bool equals(uint8_t session) const noexcept;
	/**
	 * Establishes equality on the basis of sequence and session.
	 * @param sequenceNumber reference sequence number
	 * @param session reference session
	 * @return true if equal, false otherwise
	 */
	bool equals(uint16_t sequenceNumber, uint8_t session) const noexcept;
	/**
	 * Establishes equality on the basis of length, sequence, and session.
	 * @param length reference length
	 * @param sequenceNumber reference sequence number
	 * @param session reference session
	 * @return true if equal, false otherwise
	 */
	bool equals(uint16_t length, uint16_t sequenceNumber,
			uint8_t session) const noexcept;
	/**
	 * Indicates whether another object is equal to this instance.
	 * @param control reference object
	 * @return true if equal, false otherwise
	 */
	bool equals(const MessageControl &control) const noexcept;
protected:
	/**
	 * Reads the serialized flow control data.
	 * @param data serialized flow control data
	 */
	void read(const unsigned char *data) noexcept;
	/**
	 * Serializes the flow control data.
	 * @param data output buffer
	 */
	void write(unsigned char *data) const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Reads serialized flow control data's length field.
	 * @param data serialized flow control data
	 * @return length
	 */
	static uint16_t readLength(const unsigned char *data) noexcept;
	/**
	 * Updates serialized flow control data's length field.
	 * @param data serialized flow control data
	 * @param length new length
	 */
	static void writeLength(unsigned char *data, uint16_t length) noexcept;
	/**
	 * Reads serialized flow control data's sequence number.
	 * @param data serialized flow control data
	 * @return sequence number
	 */
	static uint16_t readSequenceNumber(const unsigned char *data) noexcept;
	/**
	 * Updates serialized flow control data's sequence number.
	 * @param data serialized flow control data
	 * @param sequenceNumber new sequence number
	 */
	static void writeSequenceNumber(unsigned char *data,
			uint16_t sequenceNumber) noexcept;
	/**
	 * Reads serialized flow control data's session identifier.
	 * @param data serialized flow control data
	 * @return session
	 */
	static uint8_t readSession(const unsigned char *data) noexcept;
	/**
	 * Updates serialized flow control data's session identifier.
	 * @param data serialized flow control data
	 * @param session new session
	 */
	static void writeSession(unsigned char *data, uint8_t session) noexcept;
public:
	/*! Serialized flow control data's size in bytes */
	static constexpr unsigned int SIZE = 5;
private:
	uint16_t length;
	uint16_t sequenceNumber;
	uint8_t session;
};

} /* namespace wanhive */

#endif /* WH_UTIL_MESSAGECONTROL_H_ */
