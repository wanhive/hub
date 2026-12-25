/*
 * PQC.cpp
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

#include "PQC.h"
#include "../base/common/Exception.h"
#include "../base/security/CryptoUtils.h"
#include <climits>
#include <cstring>
#include <openssl/crypto.h>
#include <openssl/rand.h>

namespace wanhive {

PQC::PQC() noexcept {

}

PQC::~PQC() {
	EVP_CIPHER_CTX_free(aead);
}

void PQC::reset() noexcept {
	kem.reset();
	dsa.reset();
	if (aead) {
		EVP_CIPHER_CTX_reset(aead);
	}
}

bool PQC::setupKem(const char *privateKey, const char *publicKey, char *secret,
		bool text) noexcept {
	return kem.setup(privateKey, publicKey, secret, text);
}

bool PQC::loadKemPrivateKey(const char *key, char *secret, bool text) noexcept {
	return kem.loadPrivateKey(key, secret, text);
}

bool PQC::loadKemPublicKey(const char *key, bool text) noexcept {
	return kem.loadPublicKey(key, text);
}

bool PQC::setupDsa(const char *privateKey, const char *publicKey, char *secret,
		bool text) noexcept {
	return dsa.setup(privateKey, publicKey, secret, text);
}

bool PQC::loadDsaPrivateKey(const char *key, char *secret, bool text) noexcept {
	return dsa.loadPrivateKey(key, secret, text);
}

bool PQC::loadDsaPublicKey(const char *key, bool text) noexcept {
	return dsa.loadPublicKey(key, text);
}

bool PQC::encrypt() const noexcept {
	return kem.hasPublicKey();
}

bool PQC::decrypt() const noexcept {
	return kem.hasPrivateKey();
}

bool PQC::sign() const noexcept {
	return dsa.hasPrivateKey();
}

bool PQC::verify() const noexcept {
	return dsa.hasPublicKey();
}

bool PQC::encrypt(Data plaintext, Cache &ciphertext) noexcept {
	if (!encrypt() || (plaintext.length && !plaintext.base)
			|| plaintext.length > static_cast<size_t>(INT_MAX)) {
		return false;
	}

	const auto totalLength = ENCRYPTION_OVERHEAD + plaintext.length;
	if (!ciphertext.base) {
		ciphertext.length = totalLength;
		return true;
	} else if (ciphertext.length < totalLength) {
		return false;
	}

	unsigned char secretBuf[SECRET_LENGTH] { };
	Cache secret { secretBuf, sizeof(secretBuf) };
	Cache wrapped { ciphertext.base, KEM_CT_LENGTH };
	if (!encode(secret, wrapped)) {
		OPENSSL_cleanse(secretBuf, sizeof(secretBuf));
		return false;
	}

	auto iv = ciphertext.base + KEM_CT_LENGTH;
	auto body = iv + IV_LENGTH;
	auto tag = body + plaintext.length;

	CryptoUtils::clearErrors();
	auto ctx = cipherContext();
	int outLen = 0;
	int finLen = 0;

	const bool ok = ctx && (RAND_bytes(iv, static_cast<int>(IV_LENGTH)) == 1)
			&& (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr,
					nullptr) == 1)
			&& (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN,
					static_cast<int>(IV_LENGTH), nullptr) == 1)
			&& (EVP_EncryptInit_ex(ctx, nullptr, nullptr, secret.base, iv) == 1)
			&& (!plaintext.length
					|| (EVP_EncryptUpdate(ctx, body, &outLen, plaintext.base,
							static_cast<int>(plaintext.length)) == 1))
			&& (EVP_EncryptFinal_ex(ctx, body + outLen, &finLen) == 1)
			&& (static_cast<size_t>(outLen + finLen) == plaintext.length)
			&& (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG,
					static_cast<int>(TAG_LENGTH), tag) == 1);

	OPENSSL_cleanse(secretBuf, sizeof(secretBuf));
	if (ok) {
		ciphertext.length = totalLength;
	}
	return ok;
}

bool PQC::decrypt(Data ciphertext, Cache &plaintext) noexcept {
	if (!decrypt() || !ciphertext.base
			|| ciphertext.length < ENCRYPTION_OVERHEAD) {
		return false;
	}

	const auto plainLength = ciphertext.length - ENCRYPTION_OVERHEAD;
	if (plainLength > static_cast<size_t>(INT_MAX)) {
		return false;
	} else if (!plaintext.base) {
		plaintext.length = plainLength;
		return true;
	} else if (plaintext.length < plainLength) {
		return false;
	}

	unsigned char secretBuf[SECRET_LENGTH] { };
	Cache secret { secretBuf, sizeof(secretBuf) };
	const Data wrapped { ciphertext.base, KEM_CT_LENGTH };
	if (!decode(wrapped, secret)) {
		OPENSSL_cleanse(secretBuf, sizeof(secretBuf));
		return false;
	}

	auto iv = ciphertext.base + KEM_CT_LENGTH;
	auto body = iv + IV_LENGTH;
	unsigned char tag[TAG_LENGTH];
	::memcpy(tag, body + plainLength, TAG_LENGTH);

	CryptoUtils::clearErrors();
	auto ctx = cipherContext();
	int outLen = 0;
	int finLen = 0;

	const bool ok = ctx
			&& (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr,
					nullptr) == 1)
			&& (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN,
					static_cast<int>(IV_LENGTH), nullptr) == 1)
			&& (EVP_DecryptInit_ex(ctx, nullptr, nullptr, secret.base, iv) == 1)
			&& (!plainLength
					|| (EVP_DecryptUpdate(ctx, plaintext.base, &outLen, body,
							static_cast<int>(plainLength)) == 1))
			&& (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG,
					static_cast<int>(TAG_LENGTH), tag) == 1)
			&& (EVP_DecryptFinal_ex(ctx, plaintext.base + outLen, &finLen) == 1)
			&& (static_cast<size_t>(outLen + finLen) == plainLength);

	OPENSSL_cleanse(secretBuf, sizeof(secretBuf));
	if (ok) {
		plaintext.length = plainLength;
	}
	return ok;
}

bool PQC::sign(Data message, Cache &signature) noexcept {
	if (!sign()) {
		return false;
	}
	if (!signature.base) {
		signature.length = SIGNATURE_LENGTH;
		return true;
	}
	return (signature.length >= SIGNATURE_LENGTH)
			&& dsa.sign(message.base, message.length, signature.base,
					signature.length);
}

bool PQC::verify(Data message, Data signature) noexcept {
	return verify() && signature.base && (signature.length == SIGNATURE_LENGTH)
			&& dsa.verify(message.base, message.length, signature.base,
					signature.length);
}

bool PQC::encode(Cache &secret, Cache &wrapped) noexcept {
	if (!encrypt() || (bool(secret.base) != bool(wrapped.base))) {
		return false;
	}

	if (!secret.base) {
		secret.length = SECRET_LENGTH;
		wrapped.length = KEM_CT_LENGTH;
		return true;
	} else if (secret.length < SECRET_LENGTH
			|| wrapped.length < KEM_CT_LENGTH) {
		return false;
	}

	size_t secretLen = SECRET_LENGTH;
	size_t wrappedLen = KEM_CT_LENGTH;
	if (!kem.encapsulate(secret.base, secretLen, wrapped.base, wrappedLen)
			|| secretLen != SECRET_LENGTH || wrappedLen != KEM_CT_LENGTH) {
		return false;
	}

	secret.length = secretLen;
	wrapped.length = wrappedLen;
	return true;
}

bool PQC::decode(Data wrapped, Cache &secret) noexcept {
	if (!decrypt()) {
		return false;
	}

	if (!secret.base) {
		secret.length = SECRET_LENGTH;
		return true;
	} else if (!wrapped.base || wrapped.length != KEM_CT_LENGTH
			|| secret.length < SECRET_LENGTH) {
		return false;
	}

	size_t secretLen = SECRET_LENGTH;
	if (!kem.decapsulate(wrapped.base, wrapped.length, secret.base, secretLen)
			|| secretLen != SECRET_LENGTH) {
		return false;
	}

	secret.length = secretLen;
	return true;
}

size_t PQC::payload() const noexcept {
	return 0;
}

size_t PQC::ciphertext(size_t plaintextLength) const noexcept {
	return encrypt() ? (ENCRYPTION_OVERHEAD + plaintextLength) : 0;
}

size_t PQC::fingerprint(bool &fixed) const noexcept {
	fixed = true;
	return SIGNATURE_LENGTH;
}

bool PQC::envelope(size_t &secretLength, size_t &wrappedLength) const noexcept {
	secretLength = SECRET_LENGTH;
	wrappedLength = KEM_CT_LENGTH;
	return true;
}

void PQC::generateKem(const char *privateKey, const char *publicKey,
		char *secret) {
	if (!MLKem { KEM_PARAM }.generate(privateKey, publicKey, secret)) {
		throw Exception(EX_SECURITY);
	}
}

void PQC::generateDsa(const char *privateKey, const char *publicKey,
		char *secret) {
	if (!MLDsa { DSA_PARAM }.generate(privateKey, publicKey, secret)) {
		throw Exception(EX_SECURITY);
	}
}

EVP_CIPHER_CTX* PQC::cipherContext() noexcept {
	if (!aead) {
		aead = EVP_CIPHER_CTX_new();
	} else {
		EVP_CIPHER_CTX_reset(aead);
	}
	return aead;
}

} /* namespace wanhive */

