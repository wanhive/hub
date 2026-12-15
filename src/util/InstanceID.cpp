/*
 * InstanceID.cpp
 *
 * Secure instance identifier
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
