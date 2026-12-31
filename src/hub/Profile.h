/**
 * @file Profile.h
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

#ifndef WH_HUB_PROFILE_H_
#define WH_HUB_PROFILE_H_
#include "../base/Options.h"
#include "../base/security/SSLContext.h"
#include "../base/security/Trust.h"
#include "../util/Hosts.h"
#include "../util/InstanceID.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Hub's Profile
 * @details Maintains hub's operational environment.
 */
class Profile {
public:
	/**
	 * Constructor: sets configuration file's path.
	 * @param path configuration file's path
	 */
	Profile(const char *path = nullptr) noexcept;
	/**
	 * Destructor
	 */
	~Profile();
	/**
	 * Resets all settings and overrides existing configurations if necessary.
	 */
	void reset();
	//-----------------------------------------------------------------
	/**
	 * Returns the configuration options.
	 * @return configuration object
	 */
	const Options& getOptions() const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Returns the asymmetric cryptography facility.
	 * @return asymmetric cryptography object
	 */
	Trust* getPKI() const noexcept;
	/**
	 * Checks whether the host verification is enabled.
	 * @return true if enabled, false if disabled
	 */
	bool verifyHost() const noexcept;
	/**
	 * Returns the SSL context.
	 * @return SSL context (nullptr if SSL is disabled)
	 */
	SSLContext* getSSLContext() noexcept;
	/**
	 * Generates cryptographic nonce.
	 * @param hash cryptographic hash function provider
	 * @param salt salt's value
	 * @param id identifier's value, [salt, id] pair should be unique
	 * @param nonce stores the generated nonce
	 * @return true on success, false otherwise
	 */
	bool generateNonce(Hash &hash, uint64_t salt, uint64_t id,
			Digest *nonce) const noexcept;
	/**
	 * Verifies cryptographic nonce.
	 * @param hash cryptographic hash function provider
	 * @param salt salt's value
	 * @param id identifier's value
	 * @param nonce nonce's value
	 * @return true on successful verification, false otherwise
	 */
	bool verifyNonce(Hash &hash, uint64_t salt, uint64_t id,
			const Digest *nonce) const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Hosts management: returns a host's network address.
	 * @param uid host's identifier
	 * @param ni stores network address
	 */
	void getAddress(uint64_t uid, NameInfo &ni);
	/**
	 * Hosts management: reads a randomized list of host identifiers of a
	 * given type from the hosts database.
	 * @param nodes output array
	 * @param count output array's capacity
	 * @param type host's type
	 * @return identifiers count
	 */
	unsigned int getIdentifiers(unsigned long long nodes[], unsigned int count,
			int type) noexcept;
	/**
	 * Hosts management: reads a randomized list of host identifiers from a text
	 * file specified by configuration data.
	 * @param section section's name
	 * @param option option's name
	 * @param nodes output array
	 * @param count output array's capacity
	 * @return identifiers count
	 */
	unsigned int getIdentifiers(const char *section, const char *option,
			unsigned long long nodes[], unsigned int count) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Returns an application data file's path.
	 * @param context context identifier
	 * @return data file's path if exists, nullptr otherwise
	 */
	const char* getPath(int context) const noexcept;
	/**
	 * Partially reloads settings.
	 * @param context context identifier
	 */
	void refresh(int context);
private:
	void generateInstanceId();
	void loadConfiguration();
	void loadHosts();
	void loadKeys();
	void loadSSL();
	void loadHostsDatabase();
	void loadHostsFile();
	void loadKemPrivateKey();
	void loadKemPublicKey();
	void loadDsaPrivateKey();
	void loadDsaPublicKey();
	void loadSSLRoot();
	void loadSSLCertificate();
	void loadSSLKey();
private:
	char* locateConfigurationFile() noexcept;
public:
	/** Configuration file's default name */
	static const char CONF_FILE_NAME[];
	/** Configuration file's default pathname (user) */
	static const char CONF_PATH[];
	/** Configuration file's default pathname (system) */
	static const char CONF_SYSTEM_PATH[];
	/**
	 * Application data contexts (non-negative integral values).
	 */
	enum {
		CTX_OPTIONS, /**< Configuration data */
		CTX_HOSTS_DB, /**< Hosts database */
		CTX_HOSTS_FILE, /**< Hosts file */
		CTX_KEM_PRIVATE, /**< ML-KEM private key */
		CTX_KEM_PUBLIC, /**< ML-KEM public key */
		CTX_DSA_PRIVATE, /**< ML-DSA private key */
		CTX_DSA_PUBLIC, /**< ML-DSA public key */
		CTX_SSL_ROOT, /**< Root CA certificate */
		CTX_SSL_CERT, /**< SSL certificate */
		CTX_SSL_PRIVATE /**< SSL private key */
	};
private:
	InstanceID *instanceId { };
	Options options;
	Hosts hosts;

	struct {
		Trust *pki { };
		bool verify { };
	} auth;

	struct {
		SSLContext ctx;
		bool enabled { };
	} ssl;

	struct {
		char *config { };
		char *options { };
		char *hostsDB { };
		char *hostsFile { };
		char *kemPrivateKey { };
		char *kemPublicKey { };
		char *dsaPrivateKey { };
		char *dsaPublicKey { };
		char *sslRoot { };
		char *sslCertificate { };
		char *sslKey { };
	} paths;
};

} /* namespace wanhive */

#endif /* WH_HUB_PROFILE_H_ */
