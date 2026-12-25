/*
 * MLKem.cpp
 *
 * ML-KEM cipher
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

#include "MLKem.h"
#include "CryptoUtils.h"

namespace {

constexpr const char *NAMES[] = { "ML-KEM-512", "ML-KEM-768", "ML-KEM-1024" };

constexpr wanhive::MLKemParam normalize(wanhive::MLKemParam param) noexcept {
	switch (param) {
	case wanhive::ML_KEM_512:
	case wanhive::ML_KEM_768:
	case wanhive::ML_KEM_1024:
		return param;
	default:
		return wanhive::ML_KEM_512;
	}
}

}  // namespace

namespace wanhive {

MLKem::MLKem(MLKemParam param) noexcept :
		KeyPair { EVP_PKEY_NONE, NAMES[normalize(param)] }, param { normalize(
				param) } {

}

MLKem::~MLKem() {
	EVP_PKEY_CTX_free(pkeyctx);
}

bool MLKem::encapsulate(unsigned char *key, size_t &keyLength,
		unsigned char *wrapped, size_t &wrappedLength) noexcept {
	if (!getPublicKey() || (bool(key) != bool(wrapped))) {
		return false;
	}
	auto ctx = pkeyContext(Mode::ENCAPSULATE, getPublicKey());
	return ctx
			&& (EVP_PKEY_encapsulate(ctx, wrapped, &wrappedLength, key,
					&keyLength) == 1);
}

bool MLKem::decapsulate(const unsigned char *wrapped, size_t wrappedLength,
		unsigned char *key, size_t &keyLength) noexcept {
	if (!getPrivateKey() || !wrapped || !wrappedLength) {
		return false;
	}
	auto ctx = pkeyContext(Mode::DECAPSULATE, getPrivateKey());
	return ctx
			&& (EVP_PKEY_decapsulate(ctx, key, &keyLength, wrapped,
					wrappedLength) == 1);
}

bool MLKem::generate(const char *privateKey, const char *publicKey,
		char *secret) const noexcept {
	return KeyPair::generate(privateKey, publicKey, 0, secret, nullptr);
}

EVP_PKEY_CTX* MLKem::pkeyContext(Mode requested, EVP_PKEY *key) noexcept {
	CryptoUtils::clearErrors();
	const auto gen = generation();
	if (!pkeyctx || mode != requested || boundGeneration != gen) {
		EVP_PKEY_CTX_free(pkeyctx);
		pkeyctx = EVP_PKEY_CTX_new(key, nullptr);
		mode = Mode::NONE;
		boundGeneration = 0;
		if (!pkeyctx) {
			return nullptr;
		}
	}

	const int ok =
			(requested == Mode::ENCAPSULATE) ?
					EVP_PKEY_encapsulate_init(pkeyctx, nullptr) :
					EVP_PKEY_decapsulate_init(pkeyctx, nullptr);
	if (ok != 1) {
		EVP_PKEY_CTX_free(pkeyctx);
		pkeyctx = nullptr;
		mode = Mode::NONE;
		boundGeneration = 0;
		return nullptr;
	}

	mode = requested;
	boundGeneration = gen;
	return pkeyctx;
}

} /* namespace wanhive */
