/*
 * InstanceID.cpp
 *
 * Secure instance identifier
 *
 *
 * Copyright (C) 2018 Amit Kumar (amitkriit@gmail.com)
 * This program is part of the Wanhive IoT Platform.
 * Check the COPYING file for the license.
 *
 */

#include "InstanceID.h"
#include "Random.h"
#include "../base/common/reflect.h"
#include <openssl/crypto.h>
#include <cstring>

namespace wanhive {

InstanceID::InstanceID() {
	memset(buffer, 0, sizeof(buffer));
	Random().bytes(buffer, sizeof(buffer));
}

InstanceID::~InstanceID() {
	OPENSSL_cleanse(buffer, sizeof(buffer));
}

void InstanceID::generateNonce(Hash &hash, uint64_t salt, uint64_t id,
		Digest *nonce) const noexcept {
	if (nonce) {
		uint64_t block[ArraySize(buffer) + 2];
		block[0] = salt;
		block[1] = id;
		memcpy(&block[2], buffer, sizeof(buffer));
		hash.create(block, sizeof(block), nonce);
		OPENSSL_cleanse(block, sizeof(block));
	}
}

bool InstanceID::verifyNonce(Hash &hash, uint64_t salt, uint64_t id,
		const Digest *nonce) const noexcept {
	if (nonce) {
		uint64_t block[ArraySize(buffer) + 2];
		block[0] = salt;
		block[1] = id;
		memcpy(&block[2], buffer, sizeof(buffer));
		auto ret = hash.verify(nonce, block, sizeof(block));
		OPENSSL_cleanse(block, sizeof(block));
		return ret;
	} else {
		return false;
	}
}

} /* namespace wanhive */
