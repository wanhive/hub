/*
 * KeyPair.cpp
 *
 * Key pair for asymmetric cryptography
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

#include "KeyPair.h"
#include "CryptoUtils.h"
#include "../Storage.h"
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <openssl/pem.h>
#include <unistd.h>

namespace wanhive {

KeyPair::KeyPair(int nid, const char *name) noexcept :
		nid { nid }, name { name } {

}

KeyPair::~KeyPair() {
	reset();
}

bool KeyPair::setup(const char *privateKey, const char *publicKey, char *secret,
		bool text) noexcept {
	auto success = loadPublicKey(publicKey, text)
			&& loadPrivateKey(privateKey, secret, text);
	if (success) {
		return true;
	} else {
		reset();
		return false;
	}
}

void KeyPair::reset() noexcept {
	freePublicKey();
	freePrivateKey();
}

bool KeyPair::loadPrivateKey(const char *key, char *secret, bool text) noexcept {
	freePrivateKey();
	if (!key) {
		return true;
	} else if (text) {
		_private = fromText(key, false, secret);
	} else {
		_private = fromFile(key, false, secret);
	}
	return _private != nullptr;
}

bool KeyPair::loadPublicKey(const char *key, bool text) noexcept {
	freePublicKey();
	if (!key) {
		return true;
	} else if (text) {
		_public = fromText(key, true, nullptr);
	} else {
		_public = fromFile(key, true, nullptr);
	}
	return _public != nullptr;
}

void KeyPair::freePrivateKey() noexcept {
	_generation += 1;
	if (_private != _public) {
		EVP_PKEY_free(_private);
	}
	_private = nullptr;
}

void KeyPair::freePublicKey() noexcept {
	_generation += 1;
	if (_public != _private) {
		EVP_PKEY_free(_public);
	}
	_public = nullptr;
}

bool KeyPair::hasPrivateKey() const noexcept {
	return _private != nullptr;
}

bool KeyPair::hasPublicKey() const noexcept {
	return _public != nullptr;
}

unsigned int KeyPair::privateKeyBits() const noexcept {
	return bits(_private);
}

unsigned int KeyPair::publicKeyBits() const noexcept {
	return bits(_public);
}

int KeyPair::type() const noexcept {
	return nid;
}

bool KeyPair::validate(const EVP_PKEY *pkey) const noexcept {
	return pkey
			&& ((name && EVP_PKEY_is_a(pkey, name) == 1)
					|| (nid != EVP_PKEY_NONE
							&& EVP_PKEY_get_base_id(pkey) == nid));
}

bool KeyPair::isPrivateKey(EVP_PKEY *pkey) const noexcept {
	EVP_PKEY_CTX *ctx { };
	auto status = validate(pkey) && (ctx = EVP_PKEY_CTX_new(pkey, nullptr))
			&& (EVP_PKEY_private_check(ctx) == 1);
	EVP_PKEY_CTX_free(ctx);
	return status;
}

bool KeyPair::isPublicKey(EVP_PKEY *pkey) const noexcept {
	EVP_PKEY_CTX *ctx { };
	auto status = validate(pkey) && (ctx = EVP_PKEY_CTX_new(pkey, nullptr))
			&& (EVP_PKEY_public_check(ctx) == 1);
	EVP_PKEY_CTX_free(ctx);
	return status;
}

EVP_PKEY* KeyPair::getPrivateKey() const noexcept {
	return _private;
}

bool KeyPair::setPrivateKey(EVP_PKEY *pkey) noexcept {
	if (pkey == _private) {
		return true;
	} else if (!pkey || isPrivateKey(pkey)) {
		freePrivateKey();
		_private = pkey;
		return true;
	} else {
		return false;
	}
}

EVP_PKEY* KeyPair::getPublicKey() const noexcept {
	return _public;
}

bool KeyPair::setPublicKey(EVP_PKEY *pkey) noexcept {
	if (pkey == _public) {
		return true;
	} else if (!pkey || isPublicKey(pkey)) {
		freePublicKey();
		_public = pkey;
		return true;
	} else {
		return false;
	}
}

EVP_PKEY* KeyPair::generate(size_t bits) const noexcept {
	if (!name) {
		return nullptr;
	}

	CryptoUtils::clearErrors();
	auto pkey = EVP_PKEY_Q_keygen(nullptr, nullptr, name, bits);

	if (validate(pkey)) {
		return pkey;
	} else {
		EVP_PKEY_free(pkey);
		return nullptr;
	}
}

EVP_PKEY* KeyPair::generate(size_t bits) noexcept {
	if (!name) {
		return nullptr;
	}

	CryptoUtils::clearErrors();
	auto pkey = EVP_PKEY_Q_keygen(nullptr, nullptr, name, bits);

	if (validate(pkey)) {
		reset();
		_private = _public = pkey;
		return pkey;
	} else {
		EVP_PKEY_free(pkey);
		return nullptr;
	}
}

bool KeyPair::generate(const char *privateKey, const char *publicKey,
		size_t bits, char *secret, const EVP_CIPHER *cipher) const noexcept {
	if (!privateKey || !publicKey) {
		return false;
	}

	auto pkey = generate(bits);
	if (!pkey) {
		return false;
	}

	auto status = store(privateKey, pkey, false, secret, cipher)
			&& store(publicKey, pkey, true, nullptr, nullptr);
	EVP_PKEY_free(pkey);
	return status;
}

unsigned long long KeyPair::generation() const noexcept {
	return _generation;
}

unsigned int KeyPair::bits(const EVP_PKEY *pkey) noexcept {
	if (pkey) {
		return EVP_PKEY_get_bits(pkey);
	} else {
		return 0;
	}
}

unsigned int KeyPair::size(const EVP_PKEY *pkey) noexcept {
	if (pkey) {
		return EVP_PKEY_get_size(pkey);
	} else {
		return 0;
	}
}

unsigned int KeyPair::security(const EVP_PKEY *pkey) noexcept {
	if (pkey) {
		return EVP_PKEY_get_security_bits(pkey);
	} else {
		return 0;
	}
}

bool KeyPair::store(const char *path, EVP_PKEY *pkey, bool isPublic,
		char *secret, const EVP_CIPHER *cipher) noexcept {
	if (!path || !pkey) {
		return false;
	}

	auto file = Storage::open(path, "w");
	if (!file) {
		return false;
	}

	CryptoUtils::clearErrors();
	int ret = 0;
	if (isPublic) {
		ret = PEM_write_PUBKEY(file, pkey);
	} else {
		cipher = secret ? (cipher ? cipher : EVP_aes_256_cbc()) : nullptr;
		auto slen = secret ? ::strlen(secret) : 0;
		ret = PEM_write_PrivateKey(file, pkey, cipher,
				(const unsigned char*) secret, slen, nullptr, nullptr);
	}

	Storage::close(file);
	return (ret == 1);
}

EVP_PKEY* KeyPair::fromText(const char *key, bool isPublic,
		char *secret) noexcept {
	if (!key) {
		return nullptr;
	}

	CryptoUtils::clearErrors();
	auto keybio = BIO_new_mem_buf(key, -1);
	if (keybio == nullptr) {
		return nullptr;
	}

	EVP_PKEY *pkey = nullptr;
	if (isPublic) {
		pkey = PEM_read_bio_PUBKEY(keybio, nullptr, nullptr, nullptr);
	} else {
		pkey = PEM_read_bio_PrivateKey(keybio, nullptr, 0, secret);
	}

	auto valid = isPublic ? isPublicKey(pkey) : isPrivateKey(pkey);
	if (!valid) {
		EVP_PKEY_free(pkey);
		pkey = nullptr;
	}

	BIO_free_all(keybio);
	return pkey;
}

EVP_PKEY* KeyPair::fromFile(const char *path, bool isPublic,
		char *secret) noexcept {
	if (Storage::testFile(path) != 1) {
		return nullptr;
	}

	auto fp = Storage::open(path, "r");
	if (fp == nullptr) {
		return nullptr;
	}

	CryptoUtils::clearErrors();
	EVP_PKEY *pkey = nullptr;
	if (isPublic) {
		pkey = PEM_read_PUBKEY(fp, nullptr, nullptr, nullptr);
	} else {
		pkey = PEM_read_PrivateKey(fp, nullptr, 0, secret);
	}

	auto valid = isPublic ? isPublicKey(pkey) : isPrivateKey(pkey);
	if (!valid) {
		EVP_PKEY_free(pkey);
		pkey = nullptr;
	}

	Storage::close(fp);
	return pkey;
}

} /* namespace wanhive */
