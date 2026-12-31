/*
 * ConfigTool.cpp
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

#include "ConfigTool.h"
#include "../base/common/CommandLine.h"
#include "../base/common/Exception.h"
#include "../base/common/Logger.h"
#include "../base/ds/Encoding.h"
#include "../util/Hosts.h"
#include "../util/PKI.h"
#include "../util/PQC.h"
#include "../util/Verifier.h"
#include <cinttypes>
#include <cstring>
#include <iostream>

namespace wanhive {

ConfigTool::ConfigTool() noexcept {

}

ConfigTool::~ConfigTool() {

}

void ConfigTool::execute() noexcept {
	std::cout << "Select an option\n" << "1. Generate KEM keys\n"
			<< "2. Generate DSA keys\n" << "3. Manage hosts\n"
			<< "4. Generate verifier\n" << "::";

	int mode;
	std::cin >> mode;
	if (CommandLine::inputError()) {
		return;
	}

	try {
		switch (mode) {
		case 1:
			generateKEM();
			break;
		case 2:
			generateDSA();
			break;
		case 3:
			manageHosts();
			break;
		case 4:
			generateVerifier();
			break;
		default:
			std::cerr << "Invalid option" << std::endl;
			break;
		}
	} catch (const BaseException &e) {
		std::cerr << "Request denied" << std::endl;
		WH_LOG_EXCEPTION(e);
	}
}

void ConfigTool::generateKEM() {
	char pkf[1024] { };
	char skf[1024] { };
	try {
		std::cout << "Public key file: ";
		std::cin.ignore();
		std::cin.getline(pkf, sizeof(pkf));
		if (CommandLine::inputError()) {
			return;
		}
		std::cout << "Private key file: ";
		std::cin.getline(skf, sizeof(skf));
		if (CommandLine::inputError()) {
			return;
		}

		std::cout << "Generating ML-KEM keys" << std::endl;
		PQC::generateKem(skf, pkf);
	} catch (const BaseException &e) {
		throw;
	}
}

void ConfigTool::generateDSA() {
	char pkf[1024] { };
	char skf[1024] { };
	try {
		std::cout << "Public key file: ";
		std::cin.ignore();
		std::cin.getline(pkf, sizeof(pkf));
		if (CommandLine::inputError()) {
			return;
		}
		std::cout << "Private key file: ";
		std::cin.getline(skf, sizeof(skf));
		if (CommandLine::inputError()) {
			return;
		}

		std::cout << "Generating ML-DSA keys" << std::endl;
		PQC::generateDsa(skf, pkf);
	} catch (const BaseException &e) {
		throw;
	}
}

void ConfigTool::manageHosts() {
	char hf[1024] { };
	char sf[1024] { };
	unsigned int mode; //unsigned

	std::cout << "Select operation\n"
			<< "1: Dump the \"hosts\" file into an SQLite3 database\n"
			<< "2: Dump the SQLite3 \"hosts\" database into a file\n"
			<< "3: Generate a sample \"hosts\" file\n:: ";

	std::cin >> mode;
	if (CommandLine::inputError()) {
		return;
	}

	std::cin.ignore();
	if (mode <= 3) {
		std::cout << "Hosts file: ";
		std::cin.getline(hf, sizeof(hf));
		if (CommandLine::inputError()) {
			return;
		}
	}

	if (mode <= 2) {
		std::cout << "Hosts database: ";
		std::cin.getline(sf, sizeof(sf));
		if (CommandLine::inputError()) {
			return;
		}
	}
	try {
		if (mode == 1) {
			Hosts hosts(sf);
			hosts.load(hf);
		} else if (mode == 2) {
			Hosts hosts(sf, true);
			hosts.dump(hf);
		} else if (mode == 3) {
			createDummyHostsFile(hf);
		} else {
			std::cout << "Invalid option" << std::endl;
		}
	} catch (const BaseException &e) {
		throw;
	}
}

void ConfigTool::generateVerifier() {
	char name[64] { };
	char secret[64] { };
	unsigned int rounds { };

	std::cout << "Identity: ";
	std::cin.ignore();
	std::cin.getline(name, sizeof(name));
	if (CommandLine::inputError()) {
		return;
	}

	std::cout << "Password: ";
	std::cin.getline(secret, sizeof(secret));
	if (CommandLine::inputError()) {
		return;
	}

	std::cout << "Hashing rounds: ";
	std::cin >> rounds;
	if (CommandLine::inputError()) {
		return;
	}

	try {
		Data password { (const unsigned char*) secret, strlen(secret) };
		Verifier verifier(true);
		if (!verifier.compute(name, password, rounds)) {
			throw Exception(EX_OPERATION);
		}

		char buffer[4096];
		Data data;

		std::cout << "\n{\n";
		std::cout << " \"id\": \"" << name << "\",\n";
		verifier.salt(data);
		buffer[0] = '\0';
		Encoding::base16Encode(buffer, data.base, data.length, sizeof(buffer));
		std::cout << " \"salt\": \"" << buffer << "\",\n";
		verifier.secret(data);
		buffer[0] = '\0';
		Encoding::base16Encode(buffer, data.base, data.length, sizeof(buffer));
		std::cout << " \"verifier\": \"" << buffer << "\"\n";
		std::cout << "}" << std::endl;
	} catch (const BaseException &e) {
		throw;
	}
}

void ConfigTool::createDummyHostsFile(const char *path) {
	std::cout << "Generating a sample \"hosts\" file..." << std::endl;
	Hosts::dummy(path);
}

} /* namespace wanhive */
