/*
 * CryptoUtils.cpp
 *
 * OpenSSL initializer and error handler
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

#include "CryptoUtils.h"
#include <openssl/core_names.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/kdf.h>
#include <openssl/params.h>

namespace wanhive {

class CryptoUtils::initializer {
public:
	initializer() noexcept {

	}

	~initializer() {

	}
};

const CryptoUtils::initializer CryptoUtils::_init;

unsigned long CryptoUtils::getError() noexcept {
	return ERR_get_error();
}

void CryptoUtils::getErrorMessage(char *buffer, unsigned int length) noexcept {
	getErrorMessage(getError(), buffer, length);
}

void CryptoUtils::getErrorMessage(unsigned long error, char *buffer,
		unsigned int length) noexcept {
	if (buffer && length) {
		ERR_error_string_n(error, buffer, length);
	}
}

void CryptoUtils::clearErrors() noexcept {
	ERR_clear_error();
}

void CryptoUtils::wipe(void *pointer, size_t size) noexcept {
	if (pointer && size) {
		OPENSSL_cleanse(pointer, size);
	}
}

bool CryptoUtils::hkdfSha256(const unsigned char *ikm, size_t ikmLength,
		const unsigned char *salt, size_t saltLength, const unsigned char *info,
		size_t infoLength, unsigned char *out, size_t outLength) noexcept {
	constexpr size_t MAX_HKDF_SHA256_LEN = 255 * 32;
	if (!ikm || !ikmLength || !out || !outLength
			|| outLength > MAX_HKDF_SHA256_LEN || (saltLength && !salt)
			|| (infoLength && !info)) {
		return false;
	}

	clearErrors();
	auto kdf = EVP_KDF_fetch(nullptr, "HKDF", nullptr);
	if (!kdf) {
		return false;
	}

	auto ctx = EVP_KDF_CTX_new(kdf);
	EVP_KDF_free(kdf);
	if (!ctx) {
		return false;
	}

	char digest[] = "SHA256";
	OSSL_PARAM params[5] { };
	size_t n = 0;
	params[n++] = OSSL_PARAM_construct_utf8_string(OSSL_KDF_PARAM_DIGEST,
			digest, 0);
	params[n++] = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_KEY,
			const_cast<unsigned char*>(ikm), ikmLength);
	if (salt && saltLength) {
		params[n++] = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_SALT,
				const_cast<unsigned char*>(salt), saltLength);
	}
	if (info && infoLength) {
		params[n++] = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_INFO,
				const_cast<unsigned char*>(info), infoLength);
	}
	params[n] = OSSL_PARAM_construct_end();

	const bool ok = (EVP_KDF_derive(ctx, out, outLength, params) == 1);
	EVP_KDF_CTX_free(ctx);
	return ok;
}

} /* namespace wanhive */
