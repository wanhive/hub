/**
 * @file Stream.h
 *
 * Byte stream watcher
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

#ifndef WH_HUB_STREAM_H_
#define WH_HUB_STREAM_H_
#include "../reactor/Watcher.h"
#include "../base/common/Duplex.h"
#include "../base/ds/StaticCircularBuffer.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Byte Stream Watcher
 * @details Supports two-way communication over a half or full duplex channel.
 */
class Stream final: public Duplex<unsigned char>, public Watcher {
public:
	/**
	 * Constructor: assigns a file descriptor.
	 * @param fd file descriptor
	 */
	Stream(int fd) noexcept;
	/**
	 * Destructor
	 */
	~Stream();
	//-----------------------------------------------------------------
	/*
	 * Sink interface implementation
	 */
	size_t ingest(const unsigned char *src, size_t count) noexcept override;
	bool ingest(const unsigned char &src) noexcept override;
	size_t space() const noexcept override;
	bool flush() noexcept override;
	//-----------------------------------------------------------------
	/*
	 * Source interface implementation
	 */
	size_t emit(unsigned char *dest, size_t count) noexcept override;
	bool emit(unsigned char &dest) noexcept override;
	size_t available() const noexcept override;
	bool drain() noexcept override;
	//-----------------------------------------------------------------
	/*
	 * Watcher interface implementation
	 */
	void start() override;
	void stop() noexcept override;
	bool callback(void *arg) noexcept override;
	bool publish(void *arg) noexcept override;
	//-----------------------------------------------------------------
	/**
	 * Reads incoming bytes from the managed stream.
	 * @return bytes read on success, 0 if the buffer is full or if the stream
	 * is non-blocking and would block, -1 if the stream is closed cleanly.
	 */
	ssize_t read();
	/**
	 * Writes data to the managed stream.
	 * @return bytes written on success, 0 if the outgoing data queue is empty
	 */
	ssize_t write();
private:
	static constexpr unsigned IO_SIZE = 4096;
	StaticCircularBuffer<unsigned char, IO_SIZE> in;
	StaticCircularBuffer<unsigned char, IO_SIZE> out;
};

} /* namespace wanhive */

#endif /* WH_HUB_STREAM_H_ */
