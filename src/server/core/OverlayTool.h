/**
 * @file OverlayTool.h
 *
 * Overlay network tests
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

#ifndef WH_SERVER_CORE_OVERLAYTOOL_H_
#define WH_SERVER_CORE_OVERLAYTOOL_H_
#include "OverlayProtocol.h"
#include "../../hub/Identity.h"
#include "../../util/Verifier.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Overlay network tests
 */
class OverlayTool: private OverlayProtocol, private Identity {
public:
	/**
	 * Constructor: carries out basic initialization.
	 * @param path configuration file's path (can be nullptr)
	 * @param timeout socket I/O timeout in milliseconds
	 */
	OverlayTool(const char *path, unsigned int timeout) noexcept;
	/**
	 * Destructor
	 */
	~OverlayTool();
	/**
	 * Interactively runs the network tests.
	 */
	void run() noexcept;
private:
	//-----------------------------------------------------------------
	void setup();
	void execute() noexcept;
	void connect();
	void disconnect() noexcept;
	//-----------------------------------------------------------------
	/*
	 * Authentication commands
	 */
	void identifyCmd();
	void authenticateCmd();
	void authorizeCmd();
	void describeCmd();
	//-----------------------------------------------------------------
	/*
	 * Registration and bootstrap commands
	 */
	void registerCmd();
	void tokenCmd();
	void findRootCmd();
	void bootstrapCmd();
	//-----------------------------------------------------------------
	/*
	 * Pub-Sub commands
	 */
	void publishCmd();
	void subscribeCmd();
	void unsubscribeCmd();
	//-----------------------------------------------------------------
	/*
	 * Node management commands
	 */
	void getPredecessorCmd();
	void setPredecessorCmd();
	void getSuccessorCmd();
	void setSuccessorCmd();
	void getFingerCmd();
	void setFingerCmd();
	void getNeighboursCmd();
	void notifyCmd();
	//-----------------------------------------------------------------
	/*
	 * Network management commands
	 */
	void findSuccessorCmd();
	void pingCmd();
	void mapCmd();
private:
	unsigned int timeout;
	unsigned long long hostId;
	unsigned long long destinationId;
	Verifier auth;
};

} /* namespace wanhive */

#endif /* WH_SERVER_CORE_OVERLAYTOOL_H_ */
