/*
 * SSLContext.cpp
 *
 * SSL/TLS context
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

#include "SSLContext.h"
#include "CryptoUtils.h"
#include "../common/Exception.h"
#include "../unix/SystemException.h"
#include <errno.h>

namespace {

void reportReadWriteError(SSL *ssl) {
	switch (SSL_get_error(ssl, 0)) {
	case SSL_ERROR_ZERO_RETURN:
		throw wanhive::Exception(wanhive::EX_RESOURCE);
	case SSL_ERROR_SYSCALL:
		if (errno != 0) {
			throw wanhive::SystemException();
		}
		throw wanhive::Exception(wanhive::EX_RESOURCE);
	case SSL_ERROR_WANT_READ:
	case SSL_ERROR_WANT_WRITE:
		throw wanhive::SystemException(EAGAIN);
	default:
		throw wanhive::Exception(wanhive::EX_SECURITY);
	}
}

}  // namespace

namespace wanhive {

SSLContext::SSLContext() noexcept {

}

SSLContext::SSLContext(const char *certificate, const char *key) {
	try {
		setup(certificate, key);
	} catch (const BaseException &e) {
		clear();
		throw;
	}
}

SSLContext::~SSLContext() {
	clear();
}

void SSLContext::reset() noexcept {
	clear();
}

void SSLContext::setup(const char *certificate, const char *key) {
	if (!ctx && (ctx = SSL_CTX_new(TLS_method()))) {
		SSL_CTX_set_mode(ctx,
				SSL_MODE_ENABLE_PARTIAL_WRITE | SSL_MODE_ACCEPT_MOVING_WRITE_BUFFER);
		SSL_CTX_set_options(ctx, SSL_OP_ALL);
		SSL_CTX_set_min_proto_version(ctx, TLS1_2_VERSION);
	}

	if (!install(certificate, key)) {
		throw Exception(EX_SECURITY);
	}
}

void SSLContext::trust(const char *file, const char *path) {
	if (!ctx) {
		throw Exception(EX_RESOURCE);
	} else if ((file || path)
			&& (SSL_CTX_load_verify_locations(ctx, file, path) != 1)) {
		throw Exception(EX_SECURITY);
	} else if (SSL_CTX_set_default_verify_paths(ctx) != 1) {
		throw Exception(EX_SECURITY);
	} else {
		SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER, nullptr);
	}
}

SSL* SSLContext::create(int fd, bool server) {
	SSL *ssl = nullptr;
	if (!ctx) {
		throw Exception(EX_RESOURCE);
	} else if ((ssl = SSL_new(ctx)) == nullptr) {
		throw Exception(EX_SECURITY);
	} else if (SSL_set_fd(ssl, fd) != 1) {
		SSL_free(ssl);
		throw Exception(EX_SECURITY);
	} else {
		if (server) {
			SSL_set_accept_state(ssl);
		} else {
			SSL_set_connect_state(ssl);
		}
		return ssl;
	}
}

bool SSLContext::linked(const SSL *ssl) const noexcept {
	return ssl && (SSL_get_SSL_CTX(ssl) == ctx);
}

SSL* SSLContext::connect(int fd) {
	auto ssl = create(fd, false);
	CryptoUtils::clearErrors();
	if (SSL_connect(ssl) == 1 && SSLContext::verify(ssl)) {
		return ssl;
	} else {
		destroy(ssl);
		throw Exception(EX_SECURITY);
	}
}

int SSLContext::getSocket(const SSL *ssl) noexcept {
	return SSL_get_fd(ssl);
}

bool SSLContext::setSocket(SSL *ssl, int fd) noexcept {
	return ssl && (SSL_set_fd(ssl, fd) == 1);
}

bool SSLContext::verify(const SSL *ssl) noexcept {
	return ssl && (SSL_get_verify_result(ssl) == X509_V_OK);
}

int SSLContext::shutdown(SSL *ssl) noexcept {
	if (ssl) {
		return SSL_shutdown(ssl);
	} else {
		return 1;
	}
}

void SSLContext::destroy(SSL *ssl) noexcept {
	SSL_free(ssl);
}

size_t SSLContext::receive(SSL *ssl, unsigned char *buf, size_t bytes) {
	if (!ssl || (!buf && bytes)) {
		throw Exception(EX_ARGUMENT);
	} else if (!bytes) {
		return 0;
	}

	CryptoUtils::clearErrors();
	size_t index = 0;
	while (index < bytes) {
		size_t n = 0;
		if (SSL_read_ex(ssl, buf + index, bytes - index, &n) == 1) {
			index += n;
		} else {
			reportReadWriteError(ssl);
		}
	}
	return index;
}

size_t SSLContext::send(SSL *ssl, const unsigned char *buf, size_t bytes) {
	if (!ssl || (!buf && bytes)) {
		throw Exception(EX_ARGUMENT);
	} else if (!bytes) {
		return 0;
	}

	CryptoUtils::clearErrors();
	size_t index = 0;
	while (index < bytes) {
		size_t n = 0;
		if (SSL_write_ex(ssl, buf + index, bytes - index, &n) == 1) {
			index += n;
		} else {
			reportReadWriteError(ssl);
		}
	}
	return index;
}

SSL_CTX* SSLContext::get() const noexcept {
	return ctx;
}

bool SSLContext::install(const char *certificate, const char *key) noexcept {
	if (!ctx) {
		return false;
	} else {
		return (!certificate
				|| SSL_CTX_use_certificate_chain_file(ctx, certificate) == 1)
				&& (!key || (SSL_CTX_use_PrivateKey_file(ctx, key,
				SSL_FILETYPE_PEM) == 1 && SSL_CTX_check_private_key(ctx) == 1));
	}
}

void SSLContext::clear() noexcept {
	SSL_CTX_free(ctx);
	ctx = nullptr;
}

} /* namespace wanhive */

