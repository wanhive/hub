/*
 * @file MLDsa.h
 *
 * ML-DSA cipher
 *
 *
 * Copyright (C) 2026 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_SECURITY_MLDSA_H_
#define WH_BASE_SECURITY_MLDSA_H_
#include "KeyPair.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Standardized parameters
 */
enum MLDsaParam {
	ML_DSA_44, /**< Level 2 */
	ML_DSA_65, /**< Level 3 */
	ML_DSA_87 /**< Level 5 */
};

/**
 * ML-DSA cipher
 */
class MLDsa: public KeyPair {
public:
	/**
	 * Constructor: creates an empty object (no key pair).
	 */
	MLDsa(MLDsaParam param = ML_DSA_44) noexcept;
	/**
	 * Destructor
	 */
	~MLDsa();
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
	//-----------------------------------------------------------------
	/**
	 * Returns the raw public key size in bytes.
	 * @return public key size in bytes
	 */
	constexpr unsigned int publicKeySize() const noexcept {
		return publicKeySize(param);
	}
	/**
	 * Returns the raw private key size in bytes.
	 * @return private key size in bytes
	 */
	constexpr unsigned int privateKeySize() const noexcept {
		return privateKeySize(param);
	}
	/**
	 * Returns the signature size in bytes.
	 * @return signature size in bytes.
	 */
	constexpr unsigned int signatureSize() const noexcept {
		return signatureSize(param);
	}
	/**
	 * Returns the raw public key size in bytes for a parameter set.
	 * @return public key size in bytes
	 */
	static constexpr unsigned int publicKeySize(MLDsaParam param) noexcept {
		switch (param) {
		case ML_DSA_44:
			return 1312;
		case ML_DSA_65:
			return 1952;
		case ML_DSA_87:
			return 2592;
		default:
			return 0;
		}
	}
	/**
	 * Returns the raw private key size in bytes for a parameter set.
	 * @return private key size in bytes
	 */
	static constexpr unsigned int privateKeySize(MLDsaParam param) noexcept {
		switch (param) {
		case ML_DSA_44:
			return 2560;
		case ML_DSA_65:
			return 4032;
		case ML_DSA_87:
			return 4896;
		default:
			return 0;
		}
	}
	/**
	 * Returns the signature size in bytes for a parameter set.
	 * @return signature size in bytes
	 */
	static constexpr unsigned int signatureSize(MLDsaParam param) noexcept {
		switch (param) {
		case ML_DSA_44:
			return 2420;
		case ML_DSA_65:
			return 3309;
		case ML_DSA_87:
			return 4627;
		default:
			return 0;
		}
	}
private:
	enum class Mode : unsigned char {
		NONE, SIGN, VERIFY
	};
	EVP_MD_CTX* mdContext(Mode requested, EVP_PKEY *key) noexcept;
private:
	const MLDsaParam param;
	EVP_MD_CTX *mdctx { };
	unsigned long long boundGeneration { };
	Mode mode { Mode::NONE };
};

} /* namespace wanhive */

#endif /* WH_BASE_SECURITY_MLDSA_H_ */
