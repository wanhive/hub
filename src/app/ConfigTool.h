/**
 * @file ConfigTool.h
 *
 * Settings generator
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

#ifndef WH_APP_CONFIGTOOL_H_
#define WH_APP_CONFIGTOOL_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Command line tool for generating basic settings.
 */
class ConfigTool {
public:
	/**
	 * Default constructor
	 */
	ConfigTool() noexcept;
	/**
	 * Destructor
	 */
	~ConfigTool();
	/**
	 * Interactively generates application settings.
	 */
	void execute() noexcept;
private:
	static void generateKEM();
	static void generateDSA();
	static void manageHosts();
	static void generateVerifier();
private:
	static void createDummyHostsFile(const char *path);
};

} /* namespace wanhive */

#endif /* WH_APP_CONFIGTOOL_H_ */
