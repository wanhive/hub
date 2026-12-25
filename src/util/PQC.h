/**
 * @file PQC.h
 *
 * Post quantum asymmetric cryptography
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

#ifndef WH_UTIL_PQC_H_
#define WH_UTIL_PQC_H_
#include "../base/security/MLDsa.h"
#include "../base/security/MLKem.h"
#include "../base/security/Trust.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Post-quantum asymmetric cryptography (ML-KEM-768 + AES-256-GCM and ML-DSA-65)
 */
class PQC final: public Trust {
public:
	/**
	 * Default constructor: doesn't set up a key pair.
	 */
	PQC() noexcept;
	/**
	 * Destructor
	 */
	~PQC();
	//-----------------------------------------------------------------
	/**
	 * Frees the keys and restores the original settings.
	 */
	void reset() noexcept;
	//-----------------------------------------------------------------
	/**
	 * Sets up the ML-KEM-768 cipher suite.
	 * @param privateKey private key (can be nullptr)
	 * @param publicKey public key (can be nullptr)
	 * @param secret private key's pass phrase
	 * @param text true to treat the key data as in-memory PEM-encoded texts,
	 * false to treat them as PEM-encoded file paths.
	 * @return true on success, false otherwise
	 */
	bool setupKem(const char *privateKey, const char *publicKey, char *secret =
			nullptr, bool text = false) noexcept;
	/**
	 * Loads the ML-KEM-768 private key (discards existing key).
	 * @param key  private key (can be nullptr)
	 * @param secret private key's pass phrase
	 * @param text true to treat the key data as in-memory PEM-encoded text,
	 * false to treat it as a PEM-encoded file's path.
	 * @return true on success, false otherwise
	 */
	bool loadKemPrivateKey(const char *key, char *secret = nullptr, bool text =
			false) noexcept;
	/**
	 * Loads the ML-KEM-768 public key (discards existing key).
	 * @param key public key (can be nullptr)
	 * @param text true to treat the key data as in-memory PEM-encoded text,
	 * false to treat it as a PEM-encoded file's path.
	 * @return true on success, false otherwise
	 */
	bool loadKemPublicKey(const char *key, bool text = false) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Sets up the ML-DSA-65 cipher suite.
	 * @param privateKey private key (can be nullptr)
	 * @param publicKey public key (can be nullptr)
	 * @param secret private key's pass phrase
	 * @param text true to treat the key data as in-memory PEM-encoded texts,
	 * false to treat them as PEM-encoded file paths.
	 * @return true on success, false otherwise
	 */
	bool setupDsa(const char *privateKey, const char *publicKey, char *secret =
			nullptr, bool text = false) noexcept;
	/**
	 * Loads the ML-DSA-65 private key (discards existing key).
	 * @param key  private key (can be nullptr)
	 * @param secret private key's pass phrase
	 * @param text true to treat the key data as in-memory PEM-encoded text,
	 * false to treat it as a PEM-encoded file's path.
	 * @return true on success, false otherwise
	 */
	bool loadDsaPrivateKey(const char *key, char *secret = nullptr, bool text =
			false) noexcept;
	/**
	 * Loads the ML-DSA-65 public key (discards existing key).
	 * @param key public key (can be nullptr)
	 * @param text true to treat the key data as in-memory PEM-encoded text,
	 * false to treat it as a PEM-encoded file's path.
	 * @return true on success, false otherwise
	 */
	bool loadDsaPublicKey(const char *key, bool text = false) noexcept;
	//-----------------------------------------------------------------
	/*
	 * Trust interface implementation
	 */
	bool encrypt() const noexcept override;
	bool decrypt() const noexcept override;
	bool sign() const noexcept override;
	bool verify() const noexcept override;
	bool encrypt(Data plaintext, Cache &ciphertext) noexcept override;
	bool decrypt(Data ciphertext, Cache &plaintext) noexcept override;
	bool sign(Data message, Cache &signature) noexcept override;
	bool verify(Data message, Data signature) noexcept override;
	bool encode(Cache &secret, Cache &wrapped) noexcept override;
	bool decode(Data wrapped, Cache &secret) noexcept override;
	size_t payload() const noexcept override;
	size_t ciphertext(size_t plaintextLength) const noexcept override;
	size_t fingerprint(bool &fixed) const noexcept override;
	bool envelope(size_t &secretLength, size_t &wrappedLength) const noexcept
			override;
	//-----------------------------------------------------------------
	/**
	 * Generates and stores the ML-KEM-768 key pair as PEM-encoded text files.
	 * @param privateKey private key file's path
	 * @param publicKey public key file's path
	 * @param secret private key's pass phrase
	 */
	static void generateKem(const char *privateKey, const char *publicKey,
			char *secret = nullptr);
	/**
	 * Generates and stores the ML-DSA-65 key pair as PEM-encoded text files.
	 * @param privateKey private key file's path
	 * @param publicKey public key file's path
	 * @param secret private key's pass phrase
	 */
	static void generateDsa(const char *privateKey, const char *publicKey,
			char *secret = nullptr);
private:
	EVP_CIPHER_CTX* cipherContext() noexcept;
public:
	/*! ML-KEM-768 parameter */
	static constexpr MLKemParam KEM_PARAM = ML_KEM_768;
	/*! ML-DSA-65 parameter */
	static constexpr MLDsaParam DSA_PARAM = ML_DSA_65;
	/*! ML-KEM-768 encapsulated ciphertext size in bytes */
	static constexpr size_t KEM_CT_LENGTH = MLKem::ciphertextSize(KEM_PARAM);
	/*! ML-KEM-768 shared secret size in bytes */
	static constexpr size_t SECRET_LENGTH = MLKem::sharedSecretSize(KEM_PARAM);
	/*! ML-KEM-768 + AES-256-GCM IV length in bytes */
	static constexpr size_t IV_LENGTH = 12;
	/*! ML-KEM-768 + AES-256-GCM TAG length in bytes */
	static constexpr size_t TAG_LENGTH = 16;
	/*! ML-KEM-768 + AES-256-GCM encryption overhead in bytes */
	static constexpr size_t ENCRYPTION_OVERHEAD = KEM_CT_LENGTH + IV_LENGTH
			+ TAG_LENGTH;
	/*! ML-DSA-65 signature length in bytes */
	static constexpr size_t SIGNATURE_LENGTH = MLDsa::signatureSize(DSA_PARAM);
private:
	MLKem kem { KEM_PARAM };
	MLDsa dsa { DSA_PARAM };
	EVP_CIPHER_CTX *aead { };
};

} /* namespace wanhive */

#endif /* WH_UTIL_PQC_H_ */
