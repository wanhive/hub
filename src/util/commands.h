/**
 * @file commands.h
 *
 * Basic network commands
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

#ifndef WH_UTIL_COMMANDS_H_
#define WH_UTIL_COMMANDS_H_

/*! @namespace wanhive */
namespace wanhive {

/**
 * Enumeration of the basic commands
 */
enum WhpCommand {
	WH_CMD_NULL = 0, /**< Null command */
	WH_CMD_BASIC = 1, /**< Basic command */
	WH_CMD_MULTICAST = 2/**< Pub/Sub command */
};

/**
 * Enumeration of the basic qualifiers
 */
enum WhpQualifier {
	//WH_CMD_NULL
	WH_QLF_NULL = 0, /**< Null qualifier */
	WH_QLF_IDENTIFY = 1, /**< Identification request */
	WH_QLF_AUTHENTICATE = 2,/**< Authentication request */
	WH_QLF_DESCRIBE = 127, /**< Describe request */
	//WH_CMD_BASIC
	WH_QLF_REGISTER = 0, /**< Registration request */
	WH_QLF_TOKEN = 1, /**< Session key request */
	WH_QLF_FINDROOT = 2, /**< Root identification request */
	WH_QLF_BOOTSTRAP = 3, /**< Bootstrap request */
	//WH_CMD_MULTICAST
	WH_QLF_PUBLISH = 0, /**< Publish request */
	WH_QLF_SUBSCRIBE = 1, /**< Subscribe request */
	WH_QLF_UNSUBSCRIBE = 2 /**< Un-subscribe request */
};

/**
 * Enumeration of the basic status codes
 */
enum WhpStatus {
	WH_AQLF_REJECTED = 0,/**< Rejected */
	WH_AQLF_ACCEPTED = 1,/**< Accepted */
	WH_AQLF_REQUEST = 127/**< Initiated */
};

}  // namespace wanhive

#endif /* WH_UTIL_COMMANDS_H_ */
