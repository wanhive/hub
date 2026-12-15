/**
 * @file Timer.h
 *
 * Milliseconds precision timer
 *
 *
 * Copyright (C) 2018 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_TIMER_H_
#define WH_BASE_TIMER_H_
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Milliseconds precision "monotonic" time keeper
 */
class Timer {
public:
	/**
	 * Default constructor: creates a new timer.
	 */
	Timer() noexcept;
	/**
	 * Destructor
	 */
	~Timer();
	/**
	 * Resets the timer and updates it with the current time.
	 */
	void now() noexcept;
	/**
	 * Checks if the timer has exceeded the timeout value since the last reset,
	 * and if so, resets the timer.
	 * @param milliseconds timeout value in milliseconds
	 * @return true if timeout expired, false otherwise
	 */
	bool expired(unsigned int milliseconds) noexcept;
	/**
	 * Checks if the timer has exceeded the timeout value since the last reset.
	 * @param milliseconds timeout value in milliseconds
	 * @return true if timeout expired, false otherwise
	 */
	bool elapsed(unsigned int milliseconds) const noexcept;
	/**
	 * Reports the elapsed time since the most recent reset.
	 * @return elapsed time in seconds
	 */
	double elapsed() const noexcept;
	/**
	 * Sleeps for the specified duration (cannot be interrupted by signal).
	 * @param milliseconds milliseconds component
	 * @param nanoseconds nanoseconds component
	 */
	static void sleep(unsigned int milliseconds,
			unsigned int nanoseconds = 0) noexcept;
	/**
	 * Converts the current wall-clock time (UTC) to human readable string.
	 * @param buffer output buffer for storing the formatted string
	 * @param size buffer's size in bytes
	 * @param format date and time representation format
	 * @return formatted string's size in bytes on success, 0 on failure
	 */
	static size_t print(char *buffer, size_t size,
			const char *format = nullptr) noexcept;
	/**
	 * Converts unix timestamp to an ISO 8601 formatted string.
	 * @param timestamp unix timestamp with fractional seconds
	 * @param buffer stores the formatted string
	 * @param size buffer's size in bytes
	 * @return formatted string's size in bytes on success, 0 on error
	 */
	static size_t print(double timestamp, char *buffer, size_t size) noexcept;
	/**
	 * Generates 64-bit integral value for seeding the non-cryptographic RNGs.
	 * @return 64-bit (8 bytes) integral value
	 */
	static unsigned long long seed() noexcept;
private:
	static unsigned long long currentTime() noexcept;
	static double difference(unsigned long long start,
			unsigned long long end) noexcept;
public:
	/*! ISO8601 (UTC) format for date and time representation */
	static constexpr const char *ISO8601_UTC_FMT = "%Y-%m-%dT%H:%M:%SZ";
private:
	unsigned long long t;
};

} /* namespace wanhive */

#endif /* WH_BASE_TIMER_H_ */
