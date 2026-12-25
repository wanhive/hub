/**
 * @file Trust.h
 *
 * Public key cryptography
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

#ifndef WH_BASE_SECURITY_TRUST_H_
#define WH_BASE_SECURITY_TRUST_H_
#include "../ds/BufferVector.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Public key cryptography
 */
class Trust {
public:
	/**
	 * Virtual destructor.
	 */
	virtual ~Trust() = default;
	//-----------------------------------------------------------------
	/**
	 * Checks whether encryption/encapsulation is supported.
	 * @return true if encryption is available, false otherwise
	 */
	virtual bool encrypt() const noexcept = 0;
	/**
	 * Checks whether decryption/decapsulation is supported.
	 * @return true if decryption is available, false otherwise
	 */
	virtual bool decrypt() const noexcept = 0;
	/**
	 * Checks whether digital signing is supported.
	 * @return true if signing is available, false otherwise
	 */
	virtual bool sign() const noexcept = 0;
	/**
	 * Checks whether signature verification is supported.
	 * @return true if verification is available, false otherwise
	 */
	virtual bool verify() const noexcept = 0;
	//-----------------------------------------------------------------
	/**
	 * Performs public key encryption of plaintext.
	 * @param plaintext original data
	 * @param ciphertext stores the encrypted data
	 * @return true on success, false on error
	 */
	virtual bool encrypt(Data plaintext, Cache &ciphertext) noexcept = 0;
	/**
	 * Performs private key decryption of ciphertext.
	 * @param ciphertext encrypted data
	 * @param plaintext stores the original data
	 * @return true on success, false on error
	 */
	virtual bool decrypt(Data ciphertext, Cache &plaintext) noexcept = 0;
	/**
	 * Signs data using the private key.
	 * @param message original data
	 * @param signature stores the digital signature
	 * @return true on success, false on error
	 */
	virtual bool sign(Data message, Cache &signature) noexcept = 0;
	/**
	 * Verifies a digital signature using the public key.
	 * @param message original data
	 * @param signature digital signature
	 * @return true on successful verification, false on error
	 */
	virtual bool verify(Data message, Data signature) noexcept = 0;
	/**
	 * Generates a shared secret and its encapsulated form using the public key.
	 * @param secret output buffer for the shared secret (base == nullptr queries size)
	 * @param wrapped output buffer for the encapsulated key (base == nullptr queries size)
	 * @return true on success, false on error
	 */
	virtual bool encode(Cache &secret, Cache &wrapped) noexcept = 0;
	/**
	 * Recovers the shared secret from an encapsulated key using the private key.
	 * @param wrapped encapsulated key
	 * @param secret output buffer for the shared secret (base == nullptr queries size)
	 * @return true on success, false on error
	 */
	virtual bool decode(Data wrapped, Cache &secret) noexcept = 0;
	//-----------------------------------------------------------------
	/**
	 * Returns the maximum plaintext length in bytes that can be encrypted.
	 * @return maximum plaintext size in bytes, 0 if unlimited or unsupported
	 */
	virtual size_t payload() const noexcept = 0;
	/**
	 * Returns the ciphertext length in bytes for the given plaintext length.
	 * @param plaintextLength plaintext size in bytes
	 * @return ciphertext size in bytes, 0 if unsupported
	 */
	virtual size_t ciphertext(size_t plaintextLength) const noexcept = 0;
	/**
	 * Returns the maximum digital signature length in bytes.
	 * @param fixed stores true if the digital signature has a fixed size,
	 * stores false if the digital signature's size varies.
	 * @return maximum digital signature size in bytes, 0 if unsupported
	 */
	virtual size_t fingerprint(bool &fixed) const noexcept = 0;
	/**
	 * Returns the shared secret and encapsulated key sizes in bytes.
	 * @param secretLength receives the shared secret length in bytes
	 * @param wrappedLength receives the encapsulated key length in bytes
	 * @return true if KEM is supported, false otherwise
	 */
	virtual bool envelope(size_t &secretLength,
			size_t &wrappedLength) const noexcept = 0;
};

} /* namespace wanhive */

#endif /* WH_BASE_SECURITY_TRUST_H_ */
