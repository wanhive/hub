/**
 * @file Ed25519.h
 *
 * Ed25519 cipher
 *
 *
 * Copyright (C) 2025 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_SECURITY_ED25519_H_
#define WH_BASE_SECURITY_ED25519_H_
#include "KeyPair.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Ed25519 digital signature facility
 */
class Ed25519: public KeyPair {
public:
	/**
	 * Constructor: creates an empty object (no key pair).
	 */
	Ed25519() noexcept;
	/**
	 * Destructor
	 */
	~Ed25519();
	//-----------------------------------------------------------------
	/**
	 * Signs the given data.
	 * @param data data for signing
	 * @param dataLength data's size in bytes
	 * @param signature output buffer for digital signature. Set to nullptr to
	 * calculate the maximum buffer size.
	 * @param signatureLength buffer size in bytes as input and signature's
	 * size in bytes as output (value-result argument).
	 * @return true on success, false on error
	 */
	bool sign(const unsigned char *data, size_t dataLength,
			unsigned char *signature, size_t &signatureLength) noexcept;
	/**
	 * Verifies the given data.
	 * @param verifiable data
	 * @param dataLength data's size in bytes
	 * @param signature digital signature
	 * @param signatureLength signature's size in bytes
	 * @return true on successful verification, false otherwise
	 */
	bool verify(const unsigned char *data, size_t dataLength,
			const unsigned char *signature, size_t signatureLength) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Generates PEM encoded key pair.
	 * @param privateKey private key file's path
	 * @param publicKey public key file's path
	 * @param secret private key's pass phrase
	 * @return true on success, false on error
	 */
	bool generate(const char *privateKey, const char *publicKey, char *secret =
			nullptr) const noexcept;
private:
	enum class Mode : unsigned char {
		NONE, SIGN, VERIFY
	};
	EVP_MD_CTX* mdContext(Mode requested, EVP_PKEY *key) noexcept;
public:
	/*! Private and public key sizes in bytes */
	static constexpr unsigned int KEY_SIZE = 32;
	/*! Signature size in bytes */
	static constexpr unsigned int SIGNATURE_SIZE = 64;
private:
	EVP_MD_CTX *mdctx { };
	unsigned long long boundGeneration { };
	Mode mode { Mode::NONE };
};

} /* namespace wanhive */

#endif /* WH_BASE_SECURITY_ED25519_H_ */
