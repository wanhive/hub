/**
 * @file PKI.h
 *
 * Asymmetric cryptography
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

#ifndef WH_UTIL_PKI_H_
#define WH_UTIL_PKI_H_
#include "../base/security/Rsa.h"
#include "../base/security/Trust.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Asymmetric cryptography (3072-bit RSA)
 */
class PKI final: public Trust {
public:
	/**
	 * Default constructor: doesn't set up a key pair.
	 */
	PKI() noexcept;
	/**
	 * Constructor: loads key pair.
	 * @param privateKey private key (can be nullptr)
	 * @param publicKey public key (can be nullptr)
	 * @param secret private key's pass phrase
	 * @param text true to treat the key data as in-memory PEM-encoded texts,
	 * false to treat them as PEM-encoded file paths.
	 */
	PKI(const char *privateKey, const char *publicKey, char *secret = nullptr,
			bool text = false);
	/**
	 * Destructor
	 */
	~PKI();
	//-----------------------------------------------------------------
	/**
	 * Loads key pair (discards existing keys).
	 * @param privateKey private key (can be nullptr)
	 * @param publicKey public key (can be nullptr)
	 * @param secret private key's pass phrase
	 * @param text true to treat the key data as in-memory PEM-encoded texts,
	 * false to treat them as PEM-encoded file paths.
	 * @return true on success, false otherwise
	 */
	bool setup(const char *privateKey, const char *publicKey, char *secret =
			nullptr, bool text = false) noexcept;
	/**
	 * Loads private key (discards existing key).
	 * @param key private key (can be nullptr)
	 * @param secret private key's pass phrase
	 * @param text true to treat the key data as in-memory PEM-encoded text,
	 * false to treat it as a PEM-encoded file's path.
	 * @return true on success, false otherwise
	 */
	bool loadPrivateKey(const char *key, char *secret = nullptr, bool text =
			false) noexcept;
	/**
	 * Loads public key (discards existing key).
	 * @param key public key (can be nullptr)
	 * @param text true to treat the key data as in-memory PEM-encoded text,
	 * false to treat it as a PEM-encoded file's path.
	 * @return true on success, false otherwise
	 */
	bool loadPublicKey(const char *key, bool text = false) noexcept;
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
	 * Enables or disables shared secret's conditioning with HKDF-SHA256.
	 * @param enable set true to condition, set false to skip
	 */
	void harden(bool enable) noexcept;
	/**
	 * Returns the shared secret's cryptographic strength.
	 * @return true if HKDF-SHA256 conditioned, false if needs extra KDF
	 */
	bool hardened() const noexcept;
	/**
	 * Generates and stores key pair as PEM-encoded text files.
	 * @param privateKey private key file's path
	 * @param publicKey public key file's path
	 * @param secret private key's pass phrase
	 */
	static void generate(const char *privateKey, const char *publicKey,
			char *secret = nullptr);
private:
	bool basicEncode(Cache &secret, Cache &wrapped) const noexcept;
	bool basicDecode(Data wrapped, Cache &secret) const noexcept;
	bool secureEncode(Cache &secret, Cache &wrapped) const noexcept;
	bool secureDecode(Data wrapped, Cache &secret) const noexcept;
public:
	/*! Key size in bits */
	static constexpr unsigned int KEY_LENGTH = 3072;
	/*! Size of encoded block in bytes */
	static constexpr unsigned int ENCODING_LENGTH = (KEY_LENGTH / 8);
	/*! Signature size in bytes */
	static constexpr unsigned int SIGNATURE_LENGTH = ENCODING_LENGTH;
	/*! Size of encrypted data in bytes */
	static constexpr unsigned int ENCRYPTED_LENGTH = ENCODING_LENGTH;
	/*! Maximum data size (bytes) which can be encrypted (OAEP-SHA256) */
	static constexpr unsigned int PAYLOAD_LENGTH = (ENCODING_LENGTH)
			- ((2 * 256 / 8) + 2);
	/*! Derived shared secret length in bytes */
	static constexpr unsigned int SECRET_LENGTH = 32;
private:
	bool _harden { false };
	Rsa rsa;
};

} /* namespace wanhive */

#endif /* WH_UTIL_PKI_H_ */
