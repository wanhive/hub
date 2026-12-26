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
#include "../base/security/CryptoUtils.h"
#include <openssl/crypto.h>

namespace {

constexpr unsigned char KEM_INFO[] = "wanhive-pki-rsasve-v1";
constexpr size_t KEM_INFO_LEN = sizeof(KEM_INFO) - 1;

}  // namespace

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

bool PKI::encode(Cache &secret, Cache &wrapped) noexcept {
	if (hardened()) {
		return secureEncode(secret, wrapped);
	} else {
		return basicEncode(secret, wrapped);
	}
}

bool PKI::decode(Data wrapped, Cache &secret) noexcept {
	if (hardened()) {
		return secureDecode(wrapped, secret);
	} else {
		return basicDecode(wrapped, secret);
	}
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

bool PKI::envelope(size_t &secretLength, size_t &wrappedLength) const noexcept {
	secretLength = SECRET_LENGTH;
	wrappedLength = ENCODING_LENGTH;
	return true;
}

void PKI::harden(bool enable) noexcept {
	_harden = enable;
}

bool PKI::hardened() const noexcept {
	return _harden;
}

void PKI::generate(const char *privateKey, const char *publicKey,
		char *secret) {
	if (!Rsa { }.generate(privateKey, publicKey, KEY_LENGTH, secret)) {
		throw Exception(EX_SECURITY);
	}
}

bool PKI::basicEncode(Cache &secret, Cache &wrapped) const noexcept {
	if (!encrypt() || (bool(secret.base) != bool(wrapped.base))) {
		return false;
	}

	if (!secret.base) {
		secret.length = SECRET_LENGTH;
		wrapped.length = ENCODING_LENGTH;
		return true;
	} else if (secret.length < SECRET_LENGTH
			|| wrapped.length < ENCODING_LENGTH) {
		return false;
	}

	unsigned char raw[ENCODING_LENGTH] { };
	size_t rawLen = sizeof(raw);
	size_t wrappedLen = ENCODING_LENGTH;
	unsigned int digestLen = 0;
	const bool ok = rsa.encapsulate(raw, rawLen, wrapped.base, wrappedLen)
			&& (wrappedLen == ENCODING_LENGTH)
			&& (EVP_Digest(raw, rawLen, secret.base, &digestLen, EVP_sha256(),
					nullptr) == 1) && (digestLen == SECRET_LENGTH);
	OPENSSL_cleanse(raw, sizeof(raw));
	if (ok) {
		secret.length = SECRET_LENGTH;
		wrapped.length = wrappedLen;
	}
	return ok;
}

bool PKI::basicDecode(Data wrapped, Cache &secret) const noexcept {
	if (!decrypt()) {
		return false;
	}

	if (!secret.base) {
		secret.length = SECRET_LENGTH;
		return true;
	} else if (!wrapped.base || wrapped.length != ENCODING_LENGTH
			|| secret.length < SECRET_LENGTH) {
		return false;
	}

	unsigned char raw[ENCODING_LENGTH] { };
	size_t rawLen = sizeof(raw);
	unsigned int digestLen = 0;
	const bool ok = rsa.decapsulate(wrapped.base, wrapped.length, raw, rawLen)
			&& (EVP_Digest(raw, rawLen, secret.base, &digestLen, EVP_sha256(),
					nullptr) == 1) && (digestLen == SECRET_LENGTH);
	OPENSSL_cleanse(raw, sizeof(raw));
	if (ok) {
		secret.length = SECRET_LENGTH;
	}
	return ok;
}

bool PKI::secureEncode(Cache &secret, Cache &wrapped) const noexcept {
	if (!encrypt() || (bool(secret.base) != bool(wrapped.base))) {
		return false;
	}

	if (!secret.base) {
		secret.length = SECRET_LENGTH;
		wrapped.length = ENCODING_LENGTH;
		return true;
	} else if (secret.length < SECRET_LENGTH
			|| wrapped.length < ENCODING_LENGTH) {
		return false;
	}

	unsigned char rawSecret[ENCODING_LENGTH] { };
	size_t rawLen = sizeof(rawSecret);
	size_t wrappedLen = ENCODING_LENGTH;

	const bool ok = rsa.encapsulate(rawSecret, rawLen, wrapped.base, wrappedLen)
			&& (rawLen == ENCODING_LENGTH) && (wrappedLen == ENCODING_LENGTH)
			&& CryptoUtils::hkdfSha256(rawSecret, rawLen, nullptr, 0, KEM_INFO,
					KEM_INFO_LEN, secret.base, SECRET_LENGTH);

	OPENSSL_cleanse(rawSecret, sizeof(rawSecret));
	if (ok) {
		secret.length = SECRET_LENGTH;
		wrapped.length = wrappedLen;
	}
	return ok;
}

bool PKI::secureDecode(Data wrapped, Cache &secret) const noexcept {
	if (!decrypt()) {
		return false;
	}

	if (!secret.base) {
		secret.length = SECRET_LENGTH;
		return true;
	} else if (!wrapped.base || wrapped.length != ENCODING_LENGTH
			|| secret.length < SECRET_LENGTH) {
		return false;
	}

	unsigned char rawSecret[ENCODING_LENGTH] { };
	size_t rawLen = sizeof(rawSecret);

	const bool ok = rsa.decapsulate(wrapped.base, wrapped.length, rawSecret,
			rawLen) && (rawLen == ENCODING_LENGTH)
			&& CryptoUtils::hkdfSha256(rawSecret, rawLen, nullptr, 0, KEM_INFO,
					KEM_INFO_LEN, secret.base, SECRET_LENGTH);

	OPENSSL_cleanse(rawSecret, sizeof(rawSecret));
	if (ok) {
		secret.length = SECRET_LENGTH;
	}
	return ok;
}

} /* namespace wanhive */
