/*
 * MLDsa.cpp
 *
 * ML-DSA cipher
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

#include "MLDsa.h"
#include "CryptoUtils.h"

namespace {

constexpr const char *NAMES[] = { "ML-DSA-44", "ML-DSA-65", "ML-DSA-87" };

constexpr wanhive::MLDsaParam normalize(wanhive::MLDsaParam param) noexcept {
	switch (param) {
	case wanhive::ML_DSA_44:
	case wanhive::ML_DSA_65:
	case wanhive::ML_DSA_87:
		return param;
	default:
		return wanhive::ML_DSA_44;
	}
}

}  // namespace
namespace wanhive {

MLDsa::MLDsa(MLDsaParam param) noexcept :
		KeyPair { EVP_PKEY_NONE, NAMES[normalize(param)] }, param { normalize(
				param) } {

}

MLDsa::~MLDsa() {
	EVP_MD_CTX_free(mdctx);
}

bool MLDsa::sign(const unsigned char *data, size_t dataLength,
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

bool MLDsa::verify(const unsigned char *data, size_t dataLength,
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

bool MLDsa::generate(const char *privateKey, const char *publicKey,
		char *secret) const noexcept {
	return KeyPair::generate(privateKey, publicKey, 0, secret, nullptr);
}

EVP_MD_CTX* MLDsa::mdContext(Mode requested, EVP_PKEY *key) noexcept {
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
