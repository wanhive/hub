/*
 * Sha.cpp
 *
 * SHA secure hash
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

#include "Sha.h"
#include <openssl/crypto.h>

namespace wanhive {

Sha::Sha(HashType type) noexcept :
		ctx { }, _type { type }, _length { length(type) } {

}

Sha::~Sha() {
	EVP_MD_CTX_free(ctx);
}

bool Sha::init() noexcept {
	if (!ctx) {
		ctx = EVP_MD_CTX_new();
	}
	return ctx && (EVP_DigestInit_ex(ctx, type(), nullptr) == 1);
}

bool Sha::update(const void *data, size_t bytes) noexcept {
	if (ctx && (!bytes || data)) {
		return (EVP_DigestUpdate(ctx, data, bytes) == 1);
	} else {
		return false;
	}
}

bool Sha::final(unsigned char *digest, unsigned int *size) noexcept {
	if (ctx && digest) {
		return (EVP_DigestFinal_ex(ctx, digest, size) == 1);
	} else {
		return false;
	}
}

bool Sha::create(const void *data, size_t bytes, unsigned char *digest,
		unsigned int *size) noexcept {
	if ((!bytes || data) && digest) {
		return (EVP_Digest(data, bytes, digest, size, type(), nullptr) == 1);
	} else {
		return false;
	}
}

bool Sha::verify(const void *data, size_t bytes,
		const unsigned char *digest) noexcept {
	if (digest) {
		unsigned char md[MAX_MD_SIZE];
		unsigned int len { };
		return create(data, bytes, md, &len)
				&& (CRYPTO_memcmp(md, digest, len) == 0);
	} else {
		return false;
	}
}

unsigned int Sha::length() const noexcept {
	return _length;
}

const EVP_MD* Sha::type() const noexcept {
	switch (_type) {
	case WH_SHA1:
		return EVP_sha1();
	case WH_SHA256:
		return EVP_sha256();
	case WH_SHA512:
		return EVP_sha512();
	default:
		return nullptr;
	}
}

} /* namespace wanhive */
