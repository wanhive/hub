/**
 * @file CommandLine.h
 *
 * C++ iostream error handler
 *
 *
 * Copyright (C) 2019 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_COMMON_COMMANDLINE_H_
#define WH_BASE_COMMON_COMMANDLINE_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * C++ iostream error handler
 */
class CommandLine {
public:
	/**
	 * Default constructor
	 */
	CommandLine();
	/**
	 * Destructor
	 */
	~CommandLine();
	/**
	 * Consumes the cause of error while processing the input at std::cin.
	 * @param verbose set true to print a message to std::cerr on error, set
	 * false for silent operation.
	 * @return true if an error occurred, false otherwise
	 */
	static bool inputError(bool verbose = true);
};

} /* namespace wanhive */

#endif /* WH_BASE_COMMON_COMMANDLINE_H_ */
