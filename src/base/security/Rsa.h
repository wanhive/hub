/**
 * @file Rsa.h
 *
 * RSA cipher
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

#ifndef WH_BASE_SECURITY_RSA_H_
#define WH_BASE_SECURITY_RSA_H_
#include "KeyPair.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * RSA asymmetric cipher
 */
class Rsa: public KeyPair {
public:
	/**
	 * Constructor: creates an empty object (no key pair).
	 */
	Rsa() noexcept;
	/**
	 * Destructor
	 */
	~Rsa();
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
			unsigned char *wrapped, size_t &wrappedLength) const noexcept;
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
			unsigned char *key, size_t &keyLength) const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Encrypts a plain-text using RSA_PKCS1_OAEP_PADDING (SHA-256).
	 * @param data plain-text input
	 * @param dataLength plain-text's size in bytes
	 * @param encrypted output buffer for cipher-text. Set to nullptr to
	 * calculate the maximum buffer size.
	 * @param encryptedLength buffer size in bytes as input and encrypted data's
	 * size in bytes as output (value-result argument).
	 * @return true on success, false on error
	 */
	bool encrypt(const unsigned char *data, size_t dataLength,
			unsigned char *encrypted, size_t &encryptedLength) const noexcept;
	/**
	 * Decrypts a cipher-text using RSA_PKCS1_OAEP_PADDING (SHA-256).
	 * @param data cipher-text input
	 * @param dataLength cipher-text's size in bytes
	 * @param decrypted output buffer for plain-text. Set to nullptr to
	 * calculate the maximum buffer size.
	 * @param decryptedLength buffer size in bytes as input and plain-text's
	 * size in bytes as output (value-result argument).
	 * @return true on success, false on error
	 */
	bool decrypt(const unsigned char *data, size_t dataLength,
			unsigned char *decrypted, size_t &decryptedLength) const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Signs the given data using RSASSA-PSS with SHA-256.
	 * @param data data for signing
	 * @param dataLength data's size in bytes
	 * @param signature output buffer for digital signature. Set to nullptr to
	 * calculate the maximum buffer size.
	 * @param signatureLength buffer size in bytes as input and signature's
	 * size in bytes as output (value-result argument).
	 * @return true on success, false on error
	 */
	bool sign(const unsigned char *data, size_t dataLength,
			unsigned char *signature, size_t &signatureLength) const noexcept;
	/**
	 * Verifies the given data using RSASSA-PSS with SHA-256.
	 * @param data verifiable data
	 * @param dataLength data's size in bytes
	 * @param signature digital signature
	 * @param signatureLength digital signature's size in bytes
	 * @return true on successful verification, false otherwise
	 */
	bool verify(const unsigned char *data, size_t dataLength,
			const unsigned char *signature,
			size_t signatureLength) const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Generates PEM encoded key pair.
	 * @param privateKey private key file's path
	 * @param publicKey public key file's path
	 * @param bits key size in bits
	 * @param secret private key's pass phrase
	 * @return true on success, false on error
	 */
	bool generate(const char *privateKey, const char *publicKey, size_t bits,
			char *secret = nullptr) const noexcept;
};

} /* namespace wanhive */

#endif /* WH_BASE_SECURITY_RSA_H_ */
