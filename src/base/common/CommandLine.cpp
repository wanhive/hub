/*
 * CommandLine.cpp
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

#include "CommandLine.h"
#include "Exception.h"
#include <iostream>
#include <limits>

namespace wanhive {

CommandLine::CommandLine() {

}

CommandLine::~CommandLine() {

}

bool CommandLine::inputError(bool verbose) {
	try {
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			if (verbose) {
				std::cerr << "Invalid input" << std::endl;
			}
			return true;
		} else {
			return false;
		}
	} catch (...) {
		throw Exception(EX_OPERATION);
	}
}

} /* namespace wanhive */
