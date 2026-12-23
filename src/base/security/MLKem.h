/*
 * @file MLKem.h
 *
 * ML-KEM cipher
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

#ifndef WH_BASE_SECURITY_MLKEM_H_
#define WH_BASE_SECURITY_MLKEM_H_
#include "KeyPair.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Standardized parameters
 */
enum MLKemParam {
	ML_KEM_512, /**< Level 1 */
	ML_KEM_768, /**< Level 3 */
	ML_KEM_1024 /**< Level 5 */
};

/**
 * ML-KEM cipher
 */
class MLKem: public KeyPair {
public:
	/**
	 * Constructor: creates an empty object (no key pair).
	 */
	MLKem(MLKemParam param = ML_KEM_512) noexcept;
	/**
	 * Destructor
	 */
	~MLKem();
	//-----------------------------------------------------------------
	/**
	 * Performs a public key encapsulation operation.
	 * @param key shared secret output buffer
	 * @param keyLength shared secret buffer size in bytes as input and
	 * generated secret's size in bytes as output (value-result argument).
	 * @param wrapped encapsulated key output buffer, set to nullptr to
	 * calculate the maximum buffer sizes.
	 * @param wrappedLength encapsulated key buffer size in bytes as input and
	 * encapsulated data's size in bytes as output (value-result argument).
	 * @return true on success, false on error
	 */
	bool encapsulate(unsigned char *key, size_t &keyLength,
			unsigned char *wrapped, size_t &wrappedLength) noexcept;
	/**
	 * Performs a private key de-capsulation operation.
	 * @param wrapped encapsulated key
	 * @param wrappedLength encapsulated key's length
	 * @param key shared secret output buffer, set to nullptr to calculate
	 * the maximum buffer size.
	 * @param keyLength shared secret buffer size in bytes as input and
	 * generated secret's size in bytes as output (value-result argument).
	 * @return true on success, false on error
	 */
	bool decapsulate(const unsigned char *wrapped, size_t wrappedLength,
			unsigned char *key, size_t &keyLength) noexcept;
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
	 * Returns the encapsulated ciphertext size in bytes.
	 * @return ciphertext size in bytes
	 */
	constexpr unsigned int ciphertextSize() const noexcept {
		return ciphertextSize(param);
	}
	/**
	 * Returns the shared secret size in bytes.
	 * @return shared secret size in bytes
	 */
	constexpr unsigned int sharedSecretSize() const noexcept {
		return sharedSecretSize(param);
	}
	/**
	 * Returns the raw public key size in bytes for a parameter set.
	 * @return public key size in bytes
	 */
	static constexpr unsigned int publicKeySize(MLKemParam param) noexcept {
		switch (param) {
		case ML_KEM_512:
			return 800;
		case ML_KEM_768:
			return 1184;
		case ML_KEM_1024:
			return 1568;
		default:
			return 0;
		}
	}
	/**
	 * Returns the raw private key size in bytes for a parameter set.
	 * @return private key size in bytes
	 */
	static constexpr unsigned int privateKeySize(MLKemParam param) noexcept {
		switch (param) {
		case ML_KEM_512:
			return 1632;
		case ML_KEM_768:
			return 2400;
		case ML_KEM_1024:
			return 3168;
		default:
			return 0;
		}
	}
	/**
	 * Returns the encapsulated ciphertext size in bytes for a parameter set.
	 * @return ciphertext size in bytes
	 */
	static constexpr unsigned int ciphertextSize(MLKemParam param) noexcept {
		switch (param) {
		case ML_KEM_512:
			return 768;
		case ML_KEM_768:
			return 1088;
		case ML_KEM_1024:
			return 1568;
		default:
			return 0;
		}
	}
	/**
	 * Returns the shared secret size in bytes for a parameter set.
	 * @return shared secret size in bytes
	 */
	static constexpr unsigned int sharedSecretSize(MLKemParam param) noexcept {
		switch (param) {
		case ML_KEM_512:
		case ML_KEM_768:
		case ML_KEM_1024:
			return SECRET_SIZE;
		default:
			return 0;
		}
	}
private:
	enum class Mode : unsigned char {
		NONE, ENCAPSULATE, DECAPSULATE
	};
	EVP_PKEY_CTX* pkeyContext(Mode requested, EVP_PKEY *key) noexcept;
public:
	/*! Shared secret output size in bytes */
	static constexpr unsigned int SECRET_SIZE = 32;
private:
	const MLKemParam param;
	EVP_PKEY_CTX *pkeyctx { };
	unsigned long long boundGeneration { };
	Mode mode { Mode::NONE };
};

} /* namespace wanhive */

#endif /* WH_BASE_SECURITY_MLKEM_H_ */
