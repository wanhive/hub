/*
 * Socket.cpp
 *
 * Message stream watcher
 *
 *
 * Copyright (C) 2019 Amit Kumar (amitkriit@gmail.com)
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

#include "Socket.h"
#include "../base/Network.h"
#include "../base/Selector.h"
#include "../base/ds/Twiddler.h"
#include "../base/security/CryptoUtils.h"
#include "../base/unix/SystemException.h"
#include "Hub.h"
#include <openssl/crypto.h>
#include <cerrno>

namespace wanhive {

SSLContext *Socket::sslCtx { };

Socket::Socket(int fd) noexcept :
		Pooled { 0 }, Watcher { fd } {
	egress.rewind();
}

Socket::Socket(SSL *ssl) :
		Pooled { 0 } {
	egress.rewind();
	if (ssl && sslCtx && sslCtx->linked(ssl)) {
		secure.ssl = ssl;
		Descriptor::set(SSLContext::getSocket(ssl));
	} else {
		throw Exception(EX_SECURITY);
	}
}

Socket::Socket(const NameInfo &ni, bool blocking, int timeout) :
		Pooled { 0 } {
	try {
		egress.rewind();
		SocketAddress sa;
		if (!strcasecmp(ni.service, "unix")) {
			Descriptor::set(Network::unixConnect(ni.host, sa, blocking));
			setFlags(SOCKET_LOCAL);
		} else {
			Descriptor::set(Network::connect(ni, sa, blocking));
		}
		if (blocking) {
			Network::setTimeout(Descriptor::get(), timeout, timeout);
		}
		setType(SOCKET_PROXY);
	} catch (const BaseException &e) {
		Descriptor::close();
		throw;
	}
}

Socket::Socket(const char *service, unsigned int backlog, bool isUnix,
		bool blocking) :
		Pooled { 0 } {
	try {
		egress.rewind();
		SocketAddress sa;
		if (!isUnix) {
			Descriptor::set(Network::server(service, sa, blocking));
		} else {
			Descriptor::set(Network::unixServer(service, sa, blocking));
			setFlags(SOCKET_LOCAL);
		}
		Network::listen(Descriptor::get(), backlog);
		setType(SOCKET_LISTENER);
	} catch (const BaseException &e) {
		Descriptor::close();
		throw;
	}
}

Socket::~Socket() {
	cleanup();
}

void* Socket::operator new(size_t size) {
	auto p = Pooled::operator new(size);
	if (p) {
		return p;
	} else {
		throw Exception(EX_MEMORY);
	}
}

void Socket::operator delete(void *p) {
	Pooled::operator delete(p);
}

size_t Socket::emit(unsigned char *dest, size_t count) noexcept {
	return in.read(dest, count);
}

bool Socket::emit(unsigned char &dest) noexcept {
	return in.get(dest);
}

size_t Socket::available() const noexcept {
	return in.readSpace();
}

bool Socket::drain() noexcept {
	in.clear();
	return true;
}

void Socket::start() {
}

void Socket::stop() noexcept {
	if (secure.ssl && SSL_is_init_finished(secure.ssl)) {
		CryptoUtils::clearErrors();
		SSLContext::shutdown(secure.ssl);
	}
	Network::shutdown(Descriptor::get());
}

bool Socket::callback(void *arg) noexcept {
	if (getReference() != nullptr) {
		Handler<Socket> *h = static_cast<Hub*>(getReference());
		return h->handle(this);
	} else {
		return false;
	}
}

bool Socket::publish(void *arg) noexcept {
	auto msg = static_cast<Message*>(arg);
	if (msg && (!backlog || out.readSpace() < backlog) && out.put(msg)) {
		msg->link();
		setTrace(msg->getTrace());
		setFlags(WATCHER_OUT);
		return true;
	} else {
		return false;
	}
}

void Socket::setTopic(unsigned int index) noexcept {
	if (subscriptions.set(index)) {
		setFlags(WATCHER_MULTICAST);
	}
}

void Socket::clearTopic(unsigned int index) noexcept {
	subscriptions.clear(index);
	if (!subscriptions.count()) {
		clearFlags(WATCHER_MULTICAST);
	}
}

bool Socket::testTopic(unsigned int index) const noexcept {
	return subscriptions.test(index);
}

unsigned long long Socket::getOption(int name) const noexcept {
	switch (name) {
	case WATCHER_INBOUND_MAX:
		return READ_BUFFER_SIZE;
	case WATCHER_OUTBOUND_MAX:
		return backlog;
	default:
		return 0;
	}
}

void Socket::setOption(int name, unsigned long long value) noexcept {
	switch (name) {
	case WATCHER_OUTBOUND_MAX:
		backlog = Twiddler::min(value, (OUT_QUEUE_SIZE - 1));
		break;
	default:
		break;
	}
}

Staging* Socket::staging() noexcept {
	return &dump.staging;
}

const Staging* Socket::staging() const noexcept {
	return &dump.staging;
}

Cache Socket::scratch() noexcept {
	return dump.scratch.get();
}

Data Socket::scratch() const noexcept {
	return dump.scratch.get();
}

Socket* Socket::accept(bool blocking) {
	auto sfd = -1;
	try {
		SocketAddress sa;
		sfd = Network::accept(Descriptor::get(), sa, blocking);
		if (sfd == -1) {
			clearEvents(IO_READ); // Would block
			return nullptr;
		}
		auto s = new Socket(sfd);
		if (testFlags(SOCKET_LOCAL)) {
			s->setFlags(SOCKET_LOCAL);
		}
		return s;
	} catch (const BaseException &e) {
		Network::close(sfd);
		throw;
	}
}

ssize_t Socket::read() {
	if (!sslCtx || testFlags(SOCKET_LOCAL)) {
		return socketRead();
	} else {
		return secureRead();
	}
}

ssize_t Socket::write() {
	if (!sslCtx || testFlags(SOCKET_LOCAL)) {
		return socketWrite();
	} else {
		return secureWrite();
	}
}

Message* Socket::message() {
	if (next == nullptr) {
		if (in.isEmpty()) { //:-)
			return nullptr;
		}
		next = Message::create(getUid());
		if (next == nullptr) {
			return nullptr;
		}
		next->setType(getType());
		next->putTrace(getTrace());
		next->setGroup(getGroup());
		next->setMarked();
	}

	try {
		if (next->build(*this)) {
			traffic.in += 1;
			auto msg = next;
			next = nullptr;
			return msg;
		} else {
			return nullptr;
		}
	} catch (BaseException &e) {
		Message::recycle(next);
		next = nullptr;
		throw;
	}
}

unsigned long long Socket::received() const noexcept {
	return traffic.in;
}

unsigned long long Socket::sent() const noexcept {
	return traffic.out;
}

Socket* Socket::pair(int &sfd, bool blocking) {
	int sv[2] = { -1, -1 };
	try {
		Network::socketPair(sv, blocking);
		sfd = sv[1];
		auto conn = new Socket(sv[0]);
		conn->setFlags(SOCKET_LOCAL);
		conn->setType(SOCKET_PROXY);
		return conn;
	} catch (const BaseException &e) {
		if (sv[0] != -1) {
			Network::close(sv[0]);
		}
		if (sv[1] != -1) {
			Network::close(sv[1]);
		}
		throw;
	}
}

void Socket::setSSLContext(SSLContext *ctx) noexcept {
	sslCtx = ctx;
}

ssize_t Socket::socketRead() {
	ssize_t nRecv = 0;
	CircularBufferVector<unsigned char> vector;
	// Receive data into the read buffer
	if (in.getWritable(vector)) {
		auto count = (vector.part[1].length) ? 2 : 1;
		iovec iovs[2] = { { vector.part[0].base, vector.part[0].length }, {
				vector.part[1].base, vector.part[1].length } };
		if ((nRecv = Descriptor::readv(iovs, count)) > 0) {
			in.skipWrite(nRecv);
		}
	}
	return nRecv;
}

ssize_t Socket::socketWrite() {
	auto iovCount = Twiddler::min(post(), IOV_MAX);
	if (iovCount) {
		auto vec = egress.offset();
		auto nSent = Descriptor::writev(vec, iovCount);
		offload(nSent);
		return nSent;
	} else {
		// Nothing queued up
		clearFlags(WATCHER_OUT);
		return 0;
	}
}

ssize_t Socket::secureRead() {
	if (!handshake()) {
		return 0;
	}

	if (secure.callWrite) {
		return secureWrite();
	}

	ssize_t nRecv = 0;
	CircularBufferVector<unsigned char> vector;
	// Receive data into both the segments
	if (in.getWritable(vector)) {
		CryptoUtils::clearErrors();
		for (unsigned int i = 0; i < 2; i++) {
			auto data = vector.part[i].base;
			auto length = vector.part[i].length;
			if (!length) {
				break;
			}
			auto received = sslRead(data, length);
			if (received < 0) {
				return nRecv ? nRecv : -1;
			}
			nRecv += received;
			in.skipWrite(received);
			if ((size_t) received != length) { // Partial read
				break;
			}
		}
	}
	return nRecv;
}

ssize_t Socket::sslRead(void *buf, size_t count) {
	if (!secure.ssl || !buf || !count) {
		throw Exception(EX_ARGUMENT);
	}

	auto bytes = SSL_read(secure.ssl, buf, count);
	if (bytes > 0) {
		if (secure.callRead) {
			secure.callRead = false;
			setEvents(IO_READ);
			updateOutFlag();
		}
		return bytes;
	}

	switch (SSL_get_error(secure.ssl, bytes)) {
	case SSL_ERROR_WANT_READ:
		clearEvents(IO_READ);
		return 0;
	case SSL_ERROR_WANT_WRITE:
		clearEvents(IO_WR);
		setFlags(WATCHER_OUT);
		secure.callRead = true;
		return 0;
	case SSL_ERROR_ZERO_RETURN:
		return -1;
	case SSL_ERROR_SYSCALL:
		if (errno != 0) {
			throw SystemException();
		}
		return -1;
	default:
		throw Exception(EX_SECURITY);
	}
}

ssize_t Socket::secureWrite() {
	if (!handshake()) {
		return 0;
	}

	if (secure.callRead) {
		return secureRead();
	}

	auto count = post();
	if (count) {
		CryptoUtils::clearErrors();
		ssize_t nSent = 0;
		auto iovecs = egress.offset();
		for (unsigned int i = 0; i < count; i++) {
			auto data = iovecs[i].iov_base;
			auto length = iovecs[i].iov_len;
			if (!length) {
				continue;
			}

			auto sent = sslWrite(data, length);
			nSent += sent;
			if ((size_t) sent != length) { // Partial write or would block
				break;
			}
		}
		offload(nSent);
		updateOutFlag();
		return nSent;
	} else {
		// Nothing queued up
		updateOutFlag();
		return 0;
	}
}

ssize_t Socket::sslWrite(const void *buf, size_t count) {
	if (!secure.ssl || !buf || !count) {
		throw Exception(EX_ARGUMENT);
	}

	auto bytes = SSL_write(secure.ssl, buf, count);
	if (bytes > 0) {
		if (secure.callWrite) {
			clearEvents(IO_READ); // Clear temporary read trigger
			setEvents(IO_WRITE);  // Restore write interest
			secure.callWrite = false;
		}
		return bytes;
	}

	switch (SSL_get_error(secure.ssl, bytes)) {
	case SSL_ERROR_WANT_READ:
		clearEvents(IO_WR); // Will restore IO_WRITE once readable
		secure.callWrite = true;
		return 0;
	case SSL_ERROR_WANT_WRITE:
		clearEvents(IO_WRITE);
		return 0;
	case SSL_ERROR_SYSCALL:
		if (errno != 0) {
			throw SystemException();
		}
		throw Exception(EX_RESOURCE);
	case SSL_ERROR_ZERO_RETURN:
		throw Exception(EX_RESOURCE);
	default:
		throw Exception(EX_SECURITY);
	}
}

bool Socket::handshake() {
	if (!sslCtx) {
		throw Exception(EX_STATE);
	}
	if (!secure.ssl) {
		secure.ssl = sslCtx->create(Descriptor::get(), !isType(SOCKET_PROXY));
	}
	if (SSL_is_init_finished(secure.ssl)) {
		return true;
	}

	CryptoUtils::clearErrors();
	auto ret = SSL_do_handshake(secure.ssl);
	if (ret == 1) {
		if (!SSLContext::verify(secure.ssl)) {
			throw Exception(EX_SECURITY);
		}
		secure.verified = true;
		updateOutFlag();
		return true;
	}

	switch (SSL_get_error(secure.ssl, ret)) {
	case SSL_ERROR_WANT_READ:
		clearEvents(IO_WR);
		updateOutFlag();
		return false;
	case SSL_ERROR_WANT_WRITE:
		clearEvents(IO_WR);
		setFlags(WATCHER_OUT);
		return false;
	case SSL_ERROR_SYSCALL:
		if (errno != 0) {
			throw SystemException();
		}
		throw Exception(EX_RESOURCE);
	default:
		throw Exception(EX_SECURITY);
	}
}

void Socket::updateOutFlag() noexcept {
	if (secure.callRead || !out.isEmpty() || egress.hasSpace()) {
		setFlags(WATCHER_OUT);
	} else {
		clearFlags(WATCHER_OUT);
	}
}

unsigned int Socket::post() noexcept {
	if (!egress.hasSpace()) {
		CircularBufferVector<Message*> vector;
		auto space = out.getReadable(vector);
		if (space) {
			egress.clear(); // Reset for writing
			space = Twiddler::min(space, egress.capacity()); // Adjust

			auto iovecs = egress.offset();
			unsigned int count = 0;
			for (unsigned int i = 0; i < 2; ++i) { // Two parts
				auto &mvecs = vector.part[i];
				for (size_t j = 0; ((j < mvecs.length) && (count < space));
						++j) {
					auto msg = mvecs.base[j];
					iovecs[count].iov_base = msg->buffer();
					iovecs[count].iov_len =
							msg->validate() ? msg->getLength() : 0;
					++count;
				}
			}
			traffic.out += count;
			egress.setIndex(count); // Update the index
			egress.rewind();		// Prepare for reading
		}
	}

	return egress.space();
}

void Socket::offload(size_t bytes) noexcept {
	size_t sum = 0;
	unsigned int count = 0;
	auto iovecs = egress.offset();
	const auto size = egress.space();
	for (unsigned int index = 0; index < size; ++index) {
		auto &iov = iovecs[index];
		sum += iov.iov_len;
		if (sum > bytes) {
			// This IOVEC has been consumed partially
			auto length = iov.iov_len;
			iov.iov_len = (sum - bytes);
			iov.iov_base = ((unsigned char*) (iov.iov_base))
					+ (length - (sum - bytes));
			break;
		}

		// We have sent this message, recycle it
		Message *msg = nullptr;
		out.get(msg);
		Message::recycle(msg);
		++count;
	}
	egress.setIndex(egress.getIndex() + count);
}

void Socket::cleanup() noexcept {
	OPENSSL_cleanse(dump.staging.array(), dump.staging.capacity());
	dump.staging.clear();

	auto scr = dump.scratch.get();
	OPENSSL_cleanse(scr.base, scr.length);

	SSLContext::destroy(secure.ssl);
	Message::recycle(next);

	Message *msg;
	while ((out.get(msg))) {
		Message::recycle(msg);
	}
}

} /* namespace wanhive */
