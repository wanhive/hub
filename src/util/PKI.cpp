/*
 * PKI.cpp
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

#include "PKI.h"
#include "../base/common/Exception.h"

namespace wanhive {

PKI::PKI() noexcept {

}

PKI::PKI(const char *privateKey, const char *publicKey, char *secret,
		bool text) {
	if (!setup(privateKey, publicKey, secret, text)) {
		throw Exception(EX_SECURITY);
	}
}

PKI::~PKI() {

}

bool PKI::setup(const char *privateKey, const char *publicKey, char *secret,
		bool text) noexcept {
	if (loadPublicKey(publicKey, text)
			&& loadPrivateKey(privateKey, secret, text)) {
		return true;
	} else {
		rsa.reset();
		return false;
	}
}

bool PKI::loadPrivateKey(const char *key, char *secret, bool text) noexcept {
	if (!rsa.loadPrivateKey(key, secret, text)) {
		return false;
	} else if (rsa.hasPrivateKey() && rsa.privateKeyBits() != KEY_LENGTH) {
		rsa.freePrivateKey();
		return false;
	} else {
		return true;
	}
}

bool PKI::loadPublicKey(const char *key, bool text) noexcept {
	if (!rsa.loadPublicKey(key, text)) {
		return false;
	} else if (rsa.hasPublicKey() && rsa.publicKeyBits() != KEY_LENGTH) {
		rsa.freePublicKey();
		return false;
	} else {
		return true;
	}
}

bool PKI::encrypt() const noexcept {
	return rsa.hasPublicKey();
}

bool PKI::decrypt() const noexcept {
	return rsa.hasPrivateKey();
}

bool PKI::sign() const noexcept {
	return rsa.hasPrivateKey();
}

bool PKI::verify() const noexcept {
	return rsa.hasPublicKey();
}

bool PKI::encrypt(Data plaintext, Cache &ciphertext) noexcept {
	return (plaintext.length <= PAYLOAD_LENGTH)
			&& (!ciphertext.base || ciphertext.length >= ENCRYPTED_LENGTH)
			&& rsa.encrypt(plaintext.base, plaintext.length, ciphertext.base,
					ciphertext.length);
}

bool PKI::decrypt(Data ciphertext, Cache &plaintext) noexcept {
	return (!plaintext.base || plaintext.length >= ENCODING_LENGTH)
			&& (ciphertext.base && ciphertext.length == ENCRYPTED_LENGTH)
			&& rsa.decrypt(ciphertext.base, ciphertext.length, plaintext.base,
					plaintext.length);
}

bool PKI::sign(Data message, Cache &signature) noexcept {
	return (!signature.base || signature.length >= SIGNATURE_LENGTH)
			&& rsa.sign(message.base, message.length, signature.base,
					signature.length);
}

bool PKI::verify(Data message, Data signature) noexcept {
	return (signature.base) && (signature.length == SIGNATURE_LENGTH)
			&& rsa.verify(message.base, message.length, signature.base,
					signature.length);
}

size_t PKI::payload() const noexcept {
	return PAYLOAD_LENGTH;
}

size_t PKI::ciphertext(size_t plaintextLength) const noexcept {
	return (plaintextLength <= PAYLOAD_LENGTH) ? ENCRYPTED_LENGTH : 0;
}

size_t PKI::fingerprint(bool &fixed) const noexcept {
	fixed = true;
	return SIGNATURE_LENGTH;
}

void PKI::generate(const char *privateKey, const char *publicKey,
		char *secret) {
	if (!Rsa { }.generate(privateKey, publicKey, KEY_LENGTH, secret)) {
		throw Exception(EX_SECURITY);
	}
}

} /* namespace wanhive */
