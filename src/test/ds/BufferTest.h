/*
 * BufferTest.h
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

#ifndef WH_TEST_DS_BUFFERTEST_H_
#define WH_TEST_DS_BUFFERTEST_H_
#include "../../base/Thread.h"
#include "../../base/Timer.h"
#include "../../base/ds/CircularBuffer.h"
#include "../../base/ds/StaticCircularBuffer.h"

/*! @namespace wanhive */
namespace wanhive {

class BufferTest: private Task {
public:
	BufferTest() noexcept;
	~BufferTest();
	void test() noexcept;
private:
	void vectorTest() noexcept;
	void run(void *arg) noexcept final;
	void setStatus(int status) noexcept final {

	}
	int getStatus() const noexcept final {
		return 0;
	}
private:
	CircularBuffer<unsigned long, true> buf;
	StaticCircularBuffer<char, 16, false> bufv;
	static constexpr unsigned long LOOPS = 1024 * 1024 * 24;
};

} /* namespace wanhive */

#endif /* WH_TEST_DS_BUFFERTEST_H_ */
