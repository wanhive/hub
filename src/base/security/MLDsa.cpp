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

constexpr const int NIDS[] = {
NID_ML_DSA_44,
NID_ML_DSA_65,
NID_ML_DSA_87 };

constexpr const char *NAMES[] = { "ML-DSA-44", "ML-DSA-65", "ML-DSA-87" };

}  // namespace
namespace wanhive {

MLDsa::MLDsa(MLDsaParam param) noexcept :
		KeyPair { EVP_PKEY_NONE, NAMES[param] } {

}

MLDsa::~MLDsa() {
	EVP_MD_CTX_free(mdctx);
}

bool MLDsa::sign(const unsigned char *data, size_t dataLength,
		unsigned char *signature, size_t &signatureLength) noexcept {
	if (getPrivateKey() && (!dataLength || data)) {
		auto len = signatureLength;
		auto ctx = mdContext();
		//Sign the data in a single shot
		auto success = (ctx != nullptr)
				&& (EVP_DigestSignInit(ctx, nullptr, nullptr, nullptr,
						getPrivateKey()) == 1)
				&& (EVP_DigestSign(ctx, signature, &len, data, dataLength) == 1)
				&& (signatureLength = len);
		return success;
	} else {
		return false;
	}
}

bool MLDsa::verify(const unsigned char *data, size_t dataLength,
		const unsigned char *signature, size_t signatureLength) noexcept {
	if (getPublicKey() && (!dataLength || data) && signature) {
		auto ctx = mdContext();
		//Verify the data in a single shot
		auto success = (ctx != nullptr)
				&& (EVP_DigestVerifyInit(ctx, nullptr, nullptr, nullptr,
						getPublicKey()) == 1)
				&& (EVP_DigestVerify(ctx, signature, signatureLength, data,
						dataLength) == 1);
		return success;
	} else {
		return false;
	}
}

bool MLDsa::generate(const char *privateKey, const char *publicKey,
		char *secret) const noexcept {
	return KeyPair::generate(privateKey, publicKey, 0, secret, nullptr);
}

EVP_MD_CTX* MLDsa::mdContext() noexcept {
	CryptoUtils::clearErrors();
	if (mdctx) {
		EVP_MD_CTX_reset(mdctx);
	} else {
		mdctx = EVP_MD_CTX_new();
	}

	return mdctx;
}

} /* namespace wanhive */
