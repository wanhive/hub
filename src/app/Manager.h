/**
 * @file Manager.h
 *
 * Real stuff happens here
 *
 *
 * Copyright (C) 2020 Wanhive Systems Private Limited (info@wanhive.com)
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

#ifndef WH_APP_MANAGER_H_
#define WH_APP_MANAGER_H_
#include "../wanhive.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Real stuff happens here
 */
class Manager {
public:
	/**
	 * Default constructor: does nothing
	 */
	Manager() noexcept;
	/**
	 * Destructor
	 */
	~Manager();
	/**
	 * Interactively executes the main application.
	 * @param argc command line arguments count
	 * @param argv command line arguments
	 */
	static void execute(int argc, char *argv[]) noexcept;
private:
	static int parseOptions(int argc, char *argv[]) noexcept;
	static void processOptions() noexcept;
	//-----------------------------------------------------------------
	static void executeHub() noexcept;
	static void runSettingsManager() noexcept;
	static void runCommandTest() noexcept;
	static void runNetworkTest() noexcept;
	static void runComponentsTest() noexcept;
	//-----------------------------------------------------------------
	static void installSignals();
	static void restoreSignals();
	static void shutdown(int signum) noexcept;
	//-----------------------------------------------------------------
	static void printHelp(FILE *stream) noexcept;
	static void printVersion(FILE *stream) noexcept;
	static void printUsage(FILE *stream) noexcept;
	static void printContact(FILE *stream) noexcept;
	static void clear() noexcept;
private:
	struct Context {
		const char *program;
		bool menu;
		char type;
		unsigned long long uid;
		const char *config;
		Hub *hub;
	};
	static Context ctx;
};

} /* namespace wanhive */

#endif /* WH_APP_MANAGER_H_ */
