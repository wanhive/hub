/*
 * Profile.cpp
 *
 * Hub's profile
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

#include "Profile.h"
#include "../base/Storage.h"
#include "../base/System.h"
#include "../base/Timer.h"
#include "../base/common/Exception.h"
#include "../base/common/Logger.h"
#include "../base/ds/MersenneTwister.h"
#include "../util/PQC.h"
#include <cstdlib>
#include <cstring>

#ifndef WH_CONF_BASE
#define WH_CONF_BASE "~/.config/wanhive"
#endif

#ifndef WH_CONF_SYSTEM_BASE
#define WH_CONF_SYSTEM_BASE "/etc/wanhive"
#endif

#ifndef WH_CONF_FILE
#define WH_CONF_FILE "wanhive.conf"
#endif

#define WH_CONF_PATH WH_CONF_BASE "/" WH_CONF_FILE
#define WH_CONF_SYSTEM_PATH WH_CONF_SYSTEM_BASE "/" WH_CONF_FILE
#define WH_TEST_DIR WH_CONF_BASE "/testdata"

namespace wanhive {

const char Profile::CONF_FILE_NAME[] = WH_CONF_FILE;
const char Profile::CONF_PATH[] = WH_CONF_PATH;
const char Profile::CONF_SYSTEM_PATH[] = WH_CONF_SYSTEM_PATH;

Profile::Profile(const char *path) noexcept {
	paths.config = path ? strdup(path) : nullptr;
}

Profile::~Profile() {
	delete instanceId;
	delete auth.pki;
	free(paths.config);
	free(paths.options);
	free(paths.hostsDB);
	free(paths.hostsFile);
	free(paths.kemPrivateKey);
	free(paths.kemPublicKey);
	free(paths.dsaPrivateKey);
	free(paths.dsaPublicKey);
	free(paths.sslRoot);
	free(paths.sslCertificate);
	free(paths.sslKey);
}

void Profile::reset() {
	try {
		generateInstanceId();
		loadConfiguration();
		loadHosts();
		loadKeys();
		loadSSL();
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

const Options& Profile::getOptions() const noexcept {
	return options;
}

Trust* Profile::getPKI() const noexcept {
	return auth.pki;
}

bool Profile::verifyHost() const noexcept {
	return auth.verify;
}

SSLContext* Profile::getSSLContext() noexcept {
	if (ssl.enabled) {
		return &ssl.ctx;
	} else {
		return nullptr;
	}
}

bool Profile::generateNonce(Hash &hash, uint64_t salt, uint64_t id,
		Digest *nonce) const noexcept {
	if (instanceId) {
		instanceId->generateNonce(hash, salt, id, nonce);
		return true;
	} else {
		return false;
	}
}

bool Profile::verifyNonce(Hash &hash, uint64_t salt, uint64_t id,
		const Digest *nonce) const noexcept {
	if (instanceId) {
		return instanceId->verifyNonce(hash, salt, id, nonce);
	} else {
		return false;
	}
}

void Profile::getAddress(uint64_t uid, NameInfo &ni) {
	if (hosts.get(uid, ni) == 0) {
		return;
	} else {
		throw Exception(EX_OPERATION);
	}
}

unsigned int Profile::getIdentifiers(unsigned long long nodes[],
		unsigned int count, int type) noexcept {
	auto n = count;
	if (hosts.list(nodes, n, type) == 0) {
		return n;
	} else {
		return 0;
	}
}

unsigned int Profile::getIdentifiers(const char *section, const char *option,
		unsigned long long nodes[], unsigned int count) noexcept {
	//--------------------------------------------------------------------------
	//Get these boundary conditions out of the way
	if (!nodes || !count) {
		return 0;
	}
	//--------------------------------------------------------------------------
	memset(nodes, 0, count * sizeof(unsigned long long));
	auto filename = options.getPathName(section, option, nullptr);
	if (Storage::testFile(filename) != 1) {
		free(filename);
		return 0;
	}

	auto fp = Storage::open(filename, "r");
	free(filename);
	if (!fp) {
		return 0;
	}
	//--------------------------------------------------------------------------
	unsigned int i = 0;
	while (i < count && fscanf(fp, "%llu", &nodes[i]) == 1) {
		++i;
	}
	Storage::close(fp);
	//--------------------------------------------------------------------------
	//Apply Fisher–Yates shuffle algorithm
	MersenneTwister mt(Timer::seed());
	for (unsigned int x = 0; x < i; ++x) {
		auto j = mt.next() % (x + 1);
		auto tmp = nodes[j];
		nodes[j] = nodes[x];
		nodes[x] = tmp;
	}
	return i;
}

const char* Profile::getPath(int context) const noexcept {
	switch (context) {
	case CTX_OPTIONS:
		return paths.options;
	case CTX_HOSTS_DB:
		return paths.hostsDB;
	case CTX_HOSTS_FILE:
		return paths.hostsFile;
	case CTX_KEM_PRIVATE:
		return paths.kemPrivateKey;
	case CTX_KEM_PUBLIC:
		return paths.kemPublicKey;
	case CTX_DSA_PRIVATE:
		return paths.dsaPrivateKey;
	case CTX_DSA_PUBLIC:
		return paths.dsaPublicKey;
	case CTX_SSL_ROOT:
		return paths.sslRoot;
	case CTX_SSL_CERT:
		return paths.sslCertificate;
	case CTX_SSL_PRIVATE:
		return paths.sslKey;
	default:
		return nullptr;
	}
}

void Profile::refresh(int context) {
	switch (context) {
	case CTX_OPTIONS:
		reset();
		break;
	case CTX_HOSTS_DB:
		loadHostsDatabase();
		break;
	case CTX_HOSTS_FILE:
		loadHostsFile();
		break;
	case CTX_KEM_PRIVATE:
		loadKemPrivateKey();
		break;
	case CTX_KEM_PUBLIC:
		loadKemPublicKey();
		break;
	case CTX_DSA_PRIVATE:
		loadDsaPrivateKey();
		break;
	case CTX_DSA_PUBLIC:
		loadDsaPublicKey();
		break;
	case CTX_SSL_ROOT:
		loadSSLRoot();
		break;
	case CTX_SSL_CERT:
		loadSSLCertificate();
		break;
	case CTX_SSL_PRIVATE:
		loadSSLKey();
		break;
	default:
		throw Exception(EX_ARGUMENT);
		break;
	}
}

void Profile::generateInstanceId() {
	try {
		delete instanceId;
		instanceId = nullptr;
		instanceId = new InstanceID();
		WH_LOG_INFO("Instance identifier generated");
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	} catch (...) {
		WH_LOG_EXCEPTION_U();
		throw Exception(EX_MEMORY);
	}
}

void Profile::loadConfiguration() {
	try {
		free(paths.options);
		paths.options = locateConfigurationFile();
		options.clear();

		if (!paths.options) {
			WH_LOG_WARNING("No configuration file");
		} else if (options.load(paths.options)) {
			WH_LOG_INFO("Configuration loaded from %s", paths.options);
		} else {
			WH_LOG_ERROR("Could not read the configuration file %s",
					paths.options);
			free(paths.options);
			paths.options = nullptr;
			throw Exception(EX_ARGUMENT);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadHosts() {
	free(paths.hostsDB);
	free(paths.hostsFile);
	paths.hostsDB = options.getPathName("HOSTS", "database");
	if (!paths.hostsDB) {
		paths.hostsFile = options.getPathName("HOSTS", "file");
	} else {
		paths.hostsFile = nullptr;
	}
	//-----------------------------------------------------------------
	try {
		if (!paths.hostsDB && !paths.hostsFile) {
			WH_LOG_WARNING("No hosts file or database");
		} else if (paths.hostsDB) {
			loadHostsDatabase();
		} else {
			loadHostsFile();
		}
		WH_LOG_INFO("Hosts initialized");
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		free(paths.hostsDB);
		paths.hostsDB = nullptr;
		free(paths.hostsFile);
		paths.hostsFile = nullptr;
		throw;
	}
}

void Profile::loadKeys() {
	delete auth.pki;
	auth.pki = nullptr;
	free(paths.kemPrivateKey);
	free(paths.kemPublicKey);
	free(paths.dsaPrivateKey);
	free(paths.dsaPublicKey);
	paths.kemPrivateKey = options.getPathName("KEM", "private");
	paths.kemPublicKey = options.getPathName("KEM", "public");
	paths.dsaPrivateKey = options.getPathName("DSA", "private");
	paths.dsaPublicKey = options.getPathName("DSA", "public");

	const bool hasAnyKey = paths.kemPrivateKey || paths.kemPublicKey
			|| paths.dsaPrivateKey || paths.dsaPublicKey;
	const bool hasPublicKey = paths.kemPublicKey || paths.dsaPublicKey;

	auth.verify = options.getBoolean("OPT", "verify");
	if (!auth.verify) {
		WH_LOG_WARNING("Host verification disabled");
	} else if (!hasPublicKey) {
		WH_LOG_WARNING("Host verification enabled but no public key");
		auth.verify = false;
	} else {
		WH_LOG_INFO("Host verification enabled");
	}

	auto clearKeyPaths = [this]() noexcept {
		free(paths.kemPrivateKey);
		paths.kemPrivateKey = nullptr;
		free(paths.kemPublicKey);
		paths.kemPublicKey = nullptr;
		free(paths.dsaPrivateKey);
		paths.dsaPrivateKey = nullptr;
		free(paths.dsaPublicKey);
		paths.dsaPublicKey = nullptr;
	};

	try {
		if (!hasAnyKey) {
			WH_LOG_WARNING("Post-quantum cryptography disabled");
			auth.verify = false;
			return;
		}

		auto pqc = new PQC();
		if (!pqc->setupKem(paths.kemPrivateKey, paths.kemPublicKey)
				|| !pqc->setupDsa(paths.dsaPrivateKey, paths.dsaPublicKey)) {
			delete pqc;
			throw Exception(EX_SECURITY);
		}
		auth.pki = pqc;
		WH_LOG_INFO("Post-quantum cryptography enabled");
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		auth.verify = false;
		clearKeyPaths();
		throw;
	} catch (...) {
		WH_LOG_EXCEPTION_U();
		auth.verify = false;
		clearKeyPaths();
		throw Exception(EX_MEMORY);
	}
}

void Profile::loadSSL() {
	ssl.enabled = false;
	ssl.ctx.reset();

	free(paths.sslRoot);
	paths.sslRoot = nullptr;
	free(paths.sslCertificate);
	paths.sslCertificate = nullptr;
	free(paths.sslKey);
	paths.sslKey = nullptr;

	if (!options.getBoolean("SSL", "enable")) {
		WH_LOG_WARNING("SSL/TLS disabled");
		return;
	}

	paths.sslRoot = options.getPathName("SSL", "trust");
	paths.sslCertificate = options.getPathName("SSL", "certificate");
	paths.sslKey = options.getPathName("SSL", "key");
	//-----------------------------------------------------------------
	try {
		ssl.ctx.setup(paths.sslCertificate, paths.sslKey);
		ssl.ctx.trust(paths.sslRoot, nullptr);
		ssl.enabled = true;
		WH_LOG_INFO("SSL/TLS enabled");
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		ssl.ctx.reset();
		free(paths.sslRoot);
		paths.sslRoot = nullptr;
		free(paths.sslCertificate);
		paths.sslCertificate = nullptr;
		free(paths.sslKey);
		paths.sslKey = nullptr;
		throw;
	}
}

void Profile::loadHostsDatabase() {
	try {
		if (!paths.hostsDB) {
			WH_LOG_WARNING("No hosts database");
		} else {
			//Load the database file from the disk in read-only mode
			hosts.open(paths.hostsDB, true);
			WH_LOG_DEBUG("Hosts loaded from %s", paths.hostsDB);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadHostsFile() {
	try {
		if (!paths.hostsFile) {
			WH_LOG_WARNING("No hosts file");
		} else {
			//Load the hosts into in-memory database
			hosts.open(Hosts::IN_MEMORY);
			hosts.load(paths.hostsFile);
			WH_LOG_DEBUG("Hosts loaded from %s", paths.hostsFile);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadKemPrivateKey() {
	try {
		if (!auth.pki) {
			throw Exception(EX_OPERATION);
		} else if (!paths.kemPrivateKey) {
			WH_LOG_WARNING("No ML-KEM private key file");
		} else if (static_cast<PQC*>(auth.pki)->loadKemPrivateKey(
				paths.kemPrivateKey)) {
			WH_LOG_DEBUG("ML-KEM private key loaded from %s",
					paths.kemPrivateKey);
		} else {
			throw Exception(EX_SECURITY);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadKemPublicKey() {
	try {
		if (!auth.pki) {
			throw Exception(EX_OPERATION);
		} else if (!paths.kemPublicKey) {
			WH_LOG_WARNING("No ML-KEM public key file");
		} else if (static_cast<PQC*>(auth.pki)->loadKemPublicKey(
				paths.kemPublicKey)) {
			WH_LOG_DEBUG("ML-KEM public key loaded from %s",
					paths.kemPublicKey);
		} else {
			throw Exception(EX_SECURITY);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadDsaPrivateKey() {
	try {
		if (!auth.pki) {
			throw Exception(EX_OPERATION);
		} else if (!paths.dsaPrivateKey) {
			WH_LOG_WARNING("No ML-DSA private key file");
		} else if (static_cast<PQC*>(auth.pki)->loadDsaPrivateKey(
				paths.dsaPrivateKey)) {
			WH_LOG_DEBUG("ML-DSA private key loaded from %s",
					paths.dsaPrivateKey);
		} else {
			throw Exception(EX_SECURITY);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadDsaPublicKey() {
	try {
		if (!auth.pki) {
			throw Exception(EX_OPERATION);
		} else if (!paths.dsaPublicKey) {
			WH_LOG_WARNING("No ML-DSA public key file");
		} else if (static_cast<PQC*>(auth.pki)->loadDsaPublicKey(
				paths.dsaPublicKey)) {
			WH_LOG_DEBUG("ML-DSA public key loaded from %s",
					paths.dsaPublicKey);
		} else {
			throw Exception(EX_SECURITY);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadSSLRoot() {
	try {
		if (!ssl.enabled) {
			throw Exception(EX_OPERATION);
		} else if (!paths.sslRoot) {
			WH_LOG_WARNING("No Root CA certificate file");
			return;
		} else {
			ssl.ctx.trust(paths.sslRoot, nullptr);
			WH_LOG_DEBUG("Root CA certificate loaded from %s", paths.sslRoot);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadSSLCertificate() {
	try {
		if (!ssl.enabled) {
			throw Exception(EX_OPERATION);
		} else if (!paths.sslCertificate) {
			WH_LOG_WARNING("No SSL certificate file");
			return;
		} else if (paths.sslKey
				&& strcmp(paths.sslCertificate, paths.sslKey) == 0) {
			ssl.ctx.setup(paths.sslCertificate, paths.sslKey);
			WH_LOG_DEBUG("SSL/TLS certificate and private key loaded from %s",
					paths.sslCertificate);
		} else {
			ssl.ctx.setup(paths.sslCertificate, nullptr);
			WH_LOG_DEBUG("SSL/TLS certificate loaded from %s",
					paths.sslCertificate);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void Profile::loadSSLKey() {
	try {
		if (!ssl.enabled) {
			throw Exception(EX_OPERATION);
		} else if (!paths.sslKey) {
			WH_LOG_WARNING("No SSL private key file");
			return;
		} else {
			ssl.ctx.setup(nullptr, paths.sslKey);
			WH_LOG_DEBUG("SSL/TLS private key loaded from %s", paths.sslKey);
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

char* Profile::locateConfigurationFile() noexcept {
	try {
		//Configuration file's path supplied from the command line
		if (paths.config) {
			return Storage::expand(paths.config);
		}

		//For resolution of default configuration file paths
		char buffer[PATH_MAX] { };

		//STEP 1: Search in the current working directory
		System::currentWorkingDirectory(buffer, sizeof(buffer));
		strncat(buffer, "/" WH_CONF_FILE, sizeof(buffer) - strlen(buffer) - 1);
		if (Storage::testFile(buffer) == 1) {
			return strdup(buffer);
		}

		//STEP 2: Search in executable's directory
		System::executableDirectory(buffer, sizeof(buffer));
		strncat(buffer, "/" WH_CONF_FILE, sizeof(buffer) - strlen(buffer) - 1);
		if (Storage::testFile(buffer) == 1) {
			return strdup(buffer);
		}

		//STEP 3: Search in home
		auto cfgPath = Storage::expand(WH_CONF_PATH);
		if (Storage::testFile(cfgPath) == 1) {
			return cfgPath;
		} else {
			free(cfgPath);
			cfgPath = nullptr;
		}

		//STEP 4: Search in /etc/wanhive
		if (Storage::testFile(WH_CONF_SYSTEM_PATH) == 1) {
			return strdup(WH_CONF_SYSTEM_PATH);
		}

		//All attempts exhausted
		return nullptr;
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		return nullptr;
	}
}

} /* namespace wanhive */
