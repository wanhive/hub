/*
 * BufferTest.cpp
 *
 * CircularBuffer test routines
 *
 *
 * Copyright (C) 2019 Wanhive Systems Private Limited (info@wanhive.com)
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

#include "BufferTest.h"
#include <iostream>

namespace wanhive {

BufferTest::BufferTest() noexcept {

}

BufferTest::~BufferTest() {

}

void BufferTest::test() noexcept {
	try {
		buf.initialize(65536);
		Thread t(*this);
		Timer timer;
		unsigned long i = 0;
		while (i <= LOOPS) {
			if (buf.put(i)) {
				i += 1;
			}
		}
		t.join();
		std::cout << "Thread test: " << LOOPS << " loops took "
				<< timer.elapsed() << " seconds" << std::endl;

		timer.now();
		vectorTest();
		std::cout << "Vector test: " << LOOPS << " loops took "
				<< timer.elapsed() << " seconds" << std::endl;
	} catch (...) {
		std::cout << "Tests failed due to exception" << std::endl;
	}
}

void BufferTest::vectorTest() noexcept {
	CircularBufferVector<char> vector;
	char a[16];
	unsigned long i = 0;

	for (; i < LOOPS; ++i) {
		a[0] = '\0';
		bufv.write((char*) "Wanhive", 7);
		bufv.read(a, 7);
		if (a[0] != 'W') {
			break;
		}
		bufv.write((char*) "Domain", 6);
		bufv.getReadable(vector);
		bufv.skipRead(6);
	}

	if (i != LOOPS) {
		std::cout << "Vector test FAILED" << std::endl;
	}
}

void BufferTest::run(void *arg) noexcept {
	unsigned long i = 0;
	unsigned long j = 0;
	while (i < LOOPS) {
		if (!buf.get(j)) {
			continue;
		} else if (j == i) {
			i++;
		} else {
			break;
		}
	}

	if (i != LOOPS) {
		std::cout << "Thread test FAILED" << std::endl;
	}
}

} /* namespace wanhive */
