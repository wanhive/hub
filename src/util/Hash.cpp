/*
 * Hash.cpp
 *
 * Cryptographic hashing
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

#include "Hash.h"
#include "../base/ds/Encoding.h"

namespace wanhive {

Hash::Hash() noexcept :
		sha(WH_SHA512) {
}

Hash::~Hash() {

}

bool Hash::create(const void *data, size_t bytes, Digest &digest) noexcept {
	return sha.create(data, bytes, Hash::bytes(digest));
}

bool Hash::create(const void *data, size_t bytes, Digest *digest) noexcept {
	return sha.create(data, bytes, Hash::bytes(digest));
}

bool Hash::verify(const Digest &digest, const void *data, size_t bytes) noexcept {
	return sha.verify(data, bytes, Hash::bytes(digest));
}

bool Hash::verify(const Digest *digest, const void *data, size_t bytes) noexcept {
	return sha.verify(data, bytes, Hash::bytes(digest));
}

unsigned int Hash::encode(const Digest &digest, EncodedDigest &encoded) noexcept {
	return Encoding::encode(ENC_BASE64, Hash::bytes(encoded),
			Hash::bytes(digest), Hash::SIZE, sizeof(EncodedDigest));
}

unsigned int Hash::encode(const Digest *digest, EncodedDigest *encoded) noexcept {
	return Encoding::encode(ENC_BASE64, Hash::bytes(encoded),
			Hash::bytes(digest), Hash::SIZE, sizeof(EncodedDigest));
}

unsigned char* Hash::bytes(Digest &digest) noexcept {
	return digest;
}

unsigned char* Hash::bytes(Digest *digest) noexcept {
	return digest ? (*digest) : nullptr;
}

const unsigned char* Hash::bytes(const Digest &digest) noexcept {
	return digest;
}

const unsigned char* Hash::bytes(const Digest *digest) noexcept {
	return digest ? (*digest) : nullptr;
}

char* Hash::bytes(EncodedDigest &encoded) noexcept {
	return encoded;
}

char* Hash::bytes(EncodedDigest *encoded) noexcept {
	return encoded ? (*encoded) : nullptr;
}

const char* Hash::bytes(const EncodedDigest &encoded) noexcept {
	return encoded;
}

const char* Hash::bytes(const EncodedDigest *encoded) noexcept {
	return encoded ? (*encoded) : nullptr;
}

} /* namespace wanhive */
