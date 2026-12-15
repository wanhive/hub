/*
 * X25519.cpp
 *
 * X25519 key exchange
 *
 *
 * Copyright (C) 2025 Amit Kumar (amitkriit@gmail.com)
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

#include "X25519.h"
#include "CryptoUtils.h"

namespace wanhive {

X25519::X25519() noexcept :
		KeyPair { EVP_PKEY_X25519, "X25519" } {

}

X25519::~X25519() {

}

bool X25519::compute(unsigned char *data, size_t &bytes) noexcept {
	EVP_PKEY_CTX *ctx { };
	auto privateKey = getPrivateKey();
	auto publicKey = getPublicKey();
	CryptoUtils::clearErrors();
	auto success = privateKey && publicKey
			&& (ctx = EVP_PKEY_CTX_new(privateKey, nullptr))
			&& (EVP_PKEY_derive_init(ctx) == 1)
			&& (EVP_PKEY_derive_set_peer(ctx, publicKey) == 1)
			&& (EVP_PKEY_derive(ctx, data, &bytes) == 1);
	EVP_PKEY_CTX_free(ctx);
	return success;
}

bool X25519::generate(const char *privateKey, const char *publicKey,
		char *secret) const noexcept {
	return KeyPair::generate(privateKey, publicKey, 0, secret, nullptr);
}

} /* namespace wanhive */
