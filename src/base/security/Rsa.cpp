/*
 * Rsa.cpp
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

#include "Rsa.h"
#include "CryptoUtils.h"
#include <openssl/rsa.h>

namespace wanhive {

Rsa::Rsa() noexcept :
		KeyPair { EVP_PKEY_RSA, "RSA" } {

}

Rsa::~Rsa() {

}

bool Rsa::encapsulate(unsigned char *key, size_t &keyLength,
		unsigned char *wrapped, size_t &wrappedLength) const noexcept {
	if (!getPublicKey() || (bool(key) != bool(wrapped))) {
		return false;
	}

	CryptoUtils::clearErrors();
	auto ctx = EVP_PKEY_CTX_new(getPublicKey(), nullptr);
	if (!ctx) {
		return false;
	}

	auto ok = (EVP_PKEY_encapsulate_init(ctx, nullptr) > 0)
			&& (EVP_PKEY_CTX_set_kem_op(ctx, "RSASVE") > 0)
			&& (EVP_PKEY_encapsulate(ctx, wrapped, &wrappedLength, key,
					&keyLength) > 0);
	EVP_PKEY_CTX_free(ctx);
	return ok;
}

bool Rsa::decapsulate(const unsigned char *wrapped, size_t wrappedLength,
		unsigned char *key, size_t &keyLength) const noexcept {
	if (!getPrivateKey() || !wrapped || !wrappedLength) {
		return false;
	}

	CryptoUtils::clearErrors();
	auto ctx = EVP_PKEY_CTX_new(getPrivateKey(), nullptr);
	if (!ctx) {
		return false;
	}

	auto ok = (EVP_PKEY_decapsulate_init(ctx, nullptr) > 0)
			&& (EVP_PKEY_CTX_set_kem_op(ctx, "RSASVE") > 0)
			&& (EVP_PKEY_decapsulate(ctx, key, &keyLength, wrapped,
					wrappedLength) > 0);
	EVP_PKEY_CTX_free(ctx);
	return ok;
}

bool Rsa::encrypt(const unsigned char *data, size_t dataLength,
		unsigned char *encrypted, size_t &encryptedLength) const noexcept {
	if (!getPublicKey() || (dataLength && !data)) {
		return false;
	}

	CryptoUtils::clearErrors();
	auto ctx = EVP_PKEY_CTX_new(getPublicKey(), nullptr);
	if (!ctx) {
		return false;
	}

	size_t len = 0;
	auto ok = (EVP_PKEY_encrypt_init(ctx) > 0)
			&& (EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_OAEP_PADDING) > 0)
			&& (EVP_PKEY_CTX_set_rsa_oaep_md(ctx, EVP_sha256()) > 0)
			&& (EVP_PKEY_CTX_set_rsa_mgf1_md(ctx, EVP_sha256()) > 0)
			&& (EVP_PKEY_encrypt(ctx, nullptr, &len, data, dataLength) > 0);

	if (ok) {
		if (!encrypted) {
			encryptedLength = len;
		} else if (len <= encryptedLength
				&& (EVP_PKEY_encrypt(ctx, encrypted, &len, data, dataLength) > 0)) {
			encryptedLength = len;
		} else {
			ok = false;
		}
	}

	EVP_PKEY_CTX_free(ctx);
	return ok;
}

bool Rsa::decrypt(const unsigned char *data, size_t dataLength,
		unsigned char *decrypted, size_t &decryptedLength) const noexcept {
	if (!getPrivateKey() || (dataLength && !data)) {
		return false;
	}

	CryptoUtils::clearErrors();
	auto ctx = EVP_PKEY_CTX_new(getPrivateKey(), nullptr);
	if (!ctx) {
		return false;
	}

	size_t len = 0;
	auto ok = (EVP_PKEY_decrypt_init(ctx) > 0)
			&& (EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_OAEP_PADDING) > 0)
			&& (EVP_PKEY_CTX_set_rsa_oaep_md(ctx, EVP_sha256()) > 0)
			&& (EVP_PKEY_CTX_set_rsa_mgf1_md(ctx, EVP_sha256()) > 0)
			&& (EVP_PKEY_decrypt(ctx, nullptr, &len, data, dataLength) > 0);

	if (ok) {
		if (!decrypted) {
			decryptedLength = len;
		} else if (len <= decryptedLength
				&& (EVP_PKEY_decrypt(ctx, decrypted, &len, data, dataLength) > 0)) {
			decryptedLength = len;
		} else {
			ok = false;
		}
	}

	EVP_PKEY_CTX_free(ctx);
	return ok;
}

bool Rsa::sign(const unsigned char *data, size_t dataLength,
		unsigned char *signature, size_t &signatureLength) const noexcept {
	if (!getPrivateKey() || (dataLength && !data)) {
		return false;
	}

	CryptoUtils::clearErrors();
	auto mdctx = EVP_MD_CTX_new();
	if (!mdctx) {
		return false;
	}

	EVP_PKEY_CTX *pctx = nullptr;
	size_t len = 0;
	auto ok = (EVP_DigestSignInit(mdctx, &pctx, EVP_sha256(), nullptr,
			getPrivateKey()) == 1)
			&& (EVP_PKEY_CTX_set_rsa_padding(pctx, RSA_PKCS1_PSS_PADDING) > 0)
			&& (EVP_PKEY_CTX_set_rsa_pss_saltlen(pctx, RSA_PSS_SALTLEN_DIGEST)
					> 0)
			&& (EVP_DigestSign(mdctx, nullptr, &len, data, dataLength) == 1);

	if (ok) {
		if (!signature) {
			signatureLength = len;
		} else if (len <= signatureLength
				&& (EVP_DigestSign(mdctx, signature, &len, data, dataLength)
						== 1)) {
			signatureLength = len;
		} else {
			ok = false;
		}
	}

	EVP_MD_CTX_free(mdctx);
	return ok;
}

bool Rsa::verify(const unsigned char *data, size_t dataLength,
		const unsigned char *signature, size_t signatureLength) const noexcept {
	if (!getPublicKey() || (dataLength && !data) || !signature) {
		return false;
	}

	CryptoUtils::clearErrors();
	auto mdctx = EVP_MD_CTX_new();
	if (!mdctx) {
		return false;
	}

	EVP_PKEY_CTX *pctx = nullptr;
	auto ok = (EVP_DigestVerifyInit(mdctx, &pctx, EVP_sha256(), nullptr,
			getPublicKey()) == 1)
			&& (EVP_PKEY_CTX_set_rsa_padding(pctx, RSA_PKCS1_PSS_PADDING) > 0)
			&& (EVP_PKEY_CTX_set_rsa_pss_saltlen(pctx, RSA_PSS_SALTLEN_DIGEST)
					> 0)
			&& (EVP_DigestVerify(mdctx, signature, signatureLength, data,
					dataLength) == 1);

	EVP_MD_CTX_free(mdctx);
	return ok;
}

bool Rsa::generate(const char *privateKey, const char *publicKey, size_t bits,
		char *secret) const noexcept {
	return KeyPair::generate(privateKey, publicKey, bits, secret, nullptr);
}

} /* namespace wanhive */
