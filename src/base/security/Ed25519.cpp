/*
 * Ed25519.cpp
 *
 * Ed25519 cipher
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

#include "Ed25519.h"
#include "CryptoUtils.h"

namespace wanhive {

Ed25519::Ed25519() noexcept :
		KeyPair { EVP_PKEY_ED25519, "ED25519" } {

}

Ed25519::~Ed25519() {
	EVP_MD_CTX_free(mdctx);
}

bool Ed25519::sign(const unsigned char *data, size_t dataLength,
		unsigned char *signature, size_t &signatureLength) noexcept {
	auto key = getPrivateKey();
	if (key && (!dataLength || data)) {
		auto len = signatureLength;
		auto ctx = mdContext(Mode::SIGN, key);
		//Sign the data in a single shot
		if (ctx
				&& (EVP_DigestSign(ctx, signature, &len, data, dataLength) == 1)) {
			signatureLength = len;
			return true;
		}
	}
	return false;
}

bool Ed25519::verify(const unsigned char *data, size_t dataLength,
		const unsigned char *signature, size_t signatureLength) noexcept {
	auto key = getPublicKey();
	if (key && (!dataLength || data) && signature) {
		auto ctx = mdContext(Mode::VERIFY, key);
		//Verify the data in a single shot
		return ctx
				&& (EVP_DigestVerify(ctx, signature, signatureLength, data,
						dataLength) == 1);
	}
	return false;
}

bool Ed25519::generate(const char *privateKey, const char *publicKey,
		char *secret) const noexcept {
	return KeyPair::generate(privateKey, publicKey, 0, secret, nullptr);
}

EVP_MD_CTX* Ed25519::mdContext(Mode requested, EVP_PKEY *key) noexcept {
	CryptoUtils::clearErrors();
	const auto gen = generation();
	if (!mdctx) {
		mdctx = EVP_MD_CTX_new();
		if (!mdctx) {
			mode = Mode::NONE;
			boundGeneration = 0;
			return nullptr;
		}
	} else if (mode != requested || boundGeneration != gen) {
		EVP_MD_CTX_reset(mdctx);
		mode = Mode::NONE;
		boundGeneration = 0;
	}

	const int ok =
			(requested == Mode::SIGN) ?
					EVP_DigestSignInit_ex(mdctx, nullptr, nullptr, nullptr,
							nullptr, key, nullptr) :
					EVP_DigestVerifyInit_ex(mdctx, nullptr, nullptr, nullptr,
							nullptr, key, nullptr);
	if (ok != 1) {
		EVP_MD_CTX_reset(mdctx);
		mode = Mode::NONE;
		boundGeneration = 0;
		return nullptr;
	}

	mode = requested;
	boundGeneration = gen;
	return mdctx;
}

} /* namespace wanhive */
