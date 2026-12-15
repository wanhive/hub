/*
 * version.cpp
 *
 * Package information
 *
 *
 * Copyright (C) 2025 Wanhive Systems Private Limited (info@wanhive.com)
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

#include "version.h"

extern "C" const char* wh_pkg_version() {
#ifdef WH_RELEASE_VERSION
	return WH_RELEASE_VERSION;
#else
	return "";
#endif
}

extern "C" const char* wh_api_version() {
#ifdef WH_LIB_VERSION
	return WH_LIB_VERSION;
#else
	return "";
#endif
}

