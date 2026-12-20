/**
 * @file Framer.h
 *
 * Packet framer
 *
 *
 * Copyright (C) 2026 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_HUB_FRAMER_H_
#define WH_HUB_FRAMER_H_
#include "../base/common/Sink.h"
#include "../base/common/Source.h"
#include "../base/ds/BufferVector.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Protocol data unit (PDU).
 */
struct Unit {
	/*! Packet metadata */
	unsigned char meta[2];
	/*! Packet payload */
	Data data;
};

/**
 * @brief Packet Framer
 * @details Encodes and decodes COBS-framed packets with CRC-16 validation.
 */
class Framer {
public:
	/**
	 * Constructor
	 */
	Framer() noexcept;
	/**
	 * Destructor
	 */
	virtual ~Framer();
	//-----------------------------------------------------------------
	/**
	 * Encodes and queues a packet into the sink.
	 * @param sink destination byte sink
	 * @param unit packet to transmit
	 * @return true on success, false if packet is invalid or sink lacks space
	 */
	bool send(Sink<unsigned char> &sink, const Unit &unit) noexcept;
	/**
	 * Reads available bytes from the source and processes complete frames.
	 * @param source incoming byte source
	 */
	void receive(Source<unsigned char> &source) noexcept;
	/**
	 * Resets the internal receive buffer and re-synchronization state.
	 * @param sync true to synchronize, false otherwise
	 */
	void reset(bool sync = false) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Gets the maximum encoded length including the 0x00 delimiter for
	 * a given input length.
	 * @param original raw data's length in bytes
	 * @return maximum encoded length in bytes
	 */
	static size_t encodedLength(size_t original) noexcept;
	/**
	 * Gets the maximum decoded length excluding the 0x00 delimiter for
	 * a given input length.
	 * @param original encoded data's length in bytes
	 * @return maximum decoded length in bytes
	 */
	static size_t decodedLength(size_t original) noexcept;
private:
	void receive(unsigned char byte) noexcept;
	void decode() noexcept;
	//-----------------------------------------------------------------
	/**
	 * Callback invoked when a valid packet is received.
	 * @param unit decoded and verified packet (valid only during callback)
	 */
	virtual void onFrame(const Unit &unit) noexcept;
	//-----------------------------------------------------------------
public:
	/*! Maximum payload size in bytes */
	static constexpr size_t MAX_PAYLOAD = 255;
	/*! Maximum raw frame size: meta(2) + payload(255) + CRC16(2) */
	static constexpr size_t MAX_RAW = MAX_PAYLOAD + 4;
	/*! Maximum encoded frame size including COBS overhead and 0x00 delimiter */
	static constexpr size_t MAX_FRAME = MAX_RAW + (MAX_RAW / 254) + 2;
private:
	size_t received { 0 };
	bool discard { false };
	unsigned char in[MAX_FRAME] { };
	unsigned char out[MAX_FRAME + MAX_RAW] { };
};

} /* namespace wanhive */

#endif /* WH_HUB_FRAMER_H_ */
