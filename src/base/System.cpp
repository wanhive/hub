/*
 * System.cpp
 *
 * Basic system information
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

#include "System.h"
#include "unix/Environment.h"
#include "unix/FileSystem.h"
#include "unix/WorkingDirectory.h"

namespace wanhive {

const char* System::executableDirectory(char *buffer, size_t length) {
	FileSystem::readLink("/proc/self/exe", buffer, length);
	return FileSystem::directoryName(buffer);
}

char* System::currentWorkingDirectory(char *buffer, size_t length) {
	return WorkingDirectory::get(buffer, length);
}

const char* System::getEnvironment(const char *name) noexcept {
	return Environment::get(name);
}

} /* namespace wanhive */
