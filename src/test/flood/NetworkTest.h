/*
 * NetworkTest.h
 *
 * For stress testing of the Wanhive hubs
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

#ifndef WH_TEST_FLOOD_NETWORKTEST_H_
#define WH_TEST_FLOOD_NETWORKTEST_H_
#include "TestClient.h"
#include "../../base/common/Task.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Stress test of the overlay network
 */
class NetworkTest: private Task, private TestClient {
public:
	NetworkTest(uint64_t clientId, uint64_t serverId, const char *path) noexcept;
	~NetworkTest();
	static void test(const char *path) noexcept;
private:
	void flood(uint64_t destination, unsigned int iterations = 0);
	void echo(unsigned int iterations = 0);
	void produce() noexcept;
	void consume() noexcept;
	void pong();
	//-----------------------------------------------------------------
	void run(void *arg) noexcept final;
	void setStatus(int status) noexcept final {

	}
	int getStatus() const noexcept final {
		return 0;
	}
private:
	uint64_t serverId;
	uint64_t destinationId;
	unsigned int iterations;
	unsigned int nSent;
	unsigned int nReceived;
	uint16_t msgLen;
	unsigned char iobuf[Message::MTU * 2];
};

} /* namespace wanhive */

#endif /* WH_TEST_FLOOD_NETWORKTEST_H_ */
