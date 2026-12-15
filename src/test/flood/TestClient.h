/*
 * TestClient.h
 *
 * For building synchronous test clients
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

#ifndef WH_TEST_FLOOD_TESTCLIENT_H_
#define WH_TEST_FLOOD_TESTCLIENT_H_
#include "../../hub/Identity.h"
#include "../../hub/Protocol.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Connects with an existing overlay network via any participant node, including
 * the controller. Extend this class to build network testing tools. Asymmetric
 * key based authentication supported.
 */
class TestClient: protected Identity, protected Protocol {
public:
	TestClient(uint64_t id, const char *path) noexcept;
	virtual ~TestClient();
	uint64_t getHostId() const noexcept;
	void bootstrap(uint64_t id, int timeout = -1);
	virtual bool authenticate();
private:
	void connect(uint64_t id, int timeout);
private:
	uint64_t hostId;
};

} /* namespace wanhive */

#endif /* WH_TEST_FLOOD_TESTCLIENT_H_ */
