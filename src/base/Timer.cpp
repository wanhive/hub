/*
 * Timer.cpp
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

#include "Timer.h"
#include "ds/Spatial.h"
#include "ds/Twiddler.h"
#include "unix/Time.h"
#include <cerrno>
#include <cmath>
#include <cstdio>

namespace wanhive {

Timer::Timer() noexcept {
	now();
}

Timer::~Timer() {

}

void Timer::now() noexcept {
	t = currentTime();
}

bool Timer::expired(unsigned int milliseconds) noexcept {
	auto diff = ((unsigned long long) milliseconds) * Scale::MICRO_IN_MILLI;
	auto mark = currentTime();
	if ((diff == 0) || (mark < t) || ((mark - t) > diff)) {
		t = mark;
		return true;
	} else {
		return false;
	}
}

double Timer::elapsed() const noexcept {
	return difference(t, currentTime());
}

bool Timer::elapsed(unsigned int milliseconds) const noexcept {
	if (milliseconds) {
		auto diff = ((unsigned long long) milliseconds) * Scale::MICRO_IN_MILLI;
		auto mark = currentTime();
		return (mark < t) || ((mark - t) > diff);
	} else {
		return true;
	}
}

void Timer::sleep(unsigned int milliseconds, unsigned int nanoseconds) noexcept {
	auto tv = Time::convert(milliseconds, nanoseconds);
	//Sleep might get interrupted due to signal delivery
	while (nanosleep(&tv, &tv) == -1 && errno == EINTR) {
		//Loop if interrupted by a signal
	}
}

size_t Timer::print(char *buffer, size_t size, const char *format) noexcept {
	try {
		Time t(CLOCK_REALTIME); //Cannot fail
		format = (format == nullptr) ? "%Y_%m_%d-%H_%M_%S-%Z" : format;
		return t.convert(buffer, size, format); //Can fail
	} catch (...) {
		return 0;
	}
}

size_t Timer::print(double timestamp, char *buffer, size_t size) noexcept {
	if (!buffer || !size || !std::isfinite(timestamp)) {
		return 0;
	}

	auto seconds = static_cast<time_t>(timestamp);
	auto milliseconds = static_cast<long>((timestamp - seconds) * 1000);

	tm utc;
	if (gmtime_r(&seconds, &utc) == nullptr) {
		return 0;
	}

	auto offset = strftime(buffer, size, "%Y-%m-%dT%H:%M:%S", &utc);
	if (offset == 0) {
		return 0;
	}

	size = (size - offset);
	auto n = snprintf((buffer + offset), size, ".%03ldZ", milliseconds);
	if (n < 0 || ((size_t) n) >= size) {
		return 0;
	} else {
		return (offset + n);
	}
}

unsigned long long Timer::seed() noexcept {
	Time t(CLOCK_MONOTONIC); //Cannot fail
	decltype(auto) ts = t.get();
	return Twiddler::FNV1a64(&ts, sizeof(ts));
}

unsigned long long Timer::currentTime() noexcept {
	Time t(CLOCK_MONOTONIC); //Cannot fail
	decltype(auto) ts = t.get();
	return (((unsigned long long) ts.tv_sec * Scale::MICRO)
			+ (ts.tv_nsec / Scale::NANO_IN_MICRO));
}

double Timer::difference(unsigned long long start,
		unsigned long long end) noexcept {
	return ((double) (end - start) / (double) Scale::MICRO);
}

} /* namespace wanhive */
