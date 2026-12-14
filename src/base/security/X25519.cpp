/*
 * X25519.cpp
 *
 * X25519 key exchange
 *
 *
 * Copyright (C) 2025 Amit Kumar (amitkriit@gmail.com)
 * This program is part of the Wanhive IoT Platform.
 * Check the COPYING file for the license.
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
