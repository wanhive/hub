/*
 * Endpoint.cpp
 *
 * Message exchange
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

#include "Endpoint.h"
#include "commands.h"
#include "../base/common/Exception.h"
#include "../base/ds/Serializer.h"

namespace wanhive {

Endpoint::Endpoint() noexcept {

}

Endpoint::~Endpoint() {
	disconnect();
}

void Endpoint::setSSLContext(SSLContext *ctx) noexcept {
	sslContext = ctx;
}

SSLContext* Endpoint::getSSLContext() const noexcept {
	return sslContext;
}

void Endpoint::setKeyPair(Trust *pki) noexcept {
	this->pki = pki;
}

Trust* Endpoint::getKeyPair() const noexcept {
	return pki;
}

void Endpoint::connect(const NameInfo &ni, int timeout) {
	auto sfd = -1;
	try {
		SocketAddress sa;
		sfd = connect(ni, sa, timeout);
		if (sa.address.ss_family == AF_UNIX) {
			setSSLContext(nullptr);
		}
		setSocket(sfd);
	} catch (const BaseException &e) {
		Network::close(sfd);
		throw;
	}
}

void Endpoint::disconnect() {
	Network::close(sockfd);
	sockfd = -1;
	SSLContext::destroy(ssl);
	ssl = nullptr;
}

int Endpoint::getSocket() const noexcept {
	return sockfd;
}

SSL* Endpoint::getSSL() const noexcept {
	return ssl;
}

void Endpoint::setSocket(int sfd) {
	try {
		if (sfd == this->sockfd) {
			return;
		} else {
			SSL *ssl = nullptr;
			if (sslContext) {
				ssl = sslContext->connect(sfd);
			}
			//No error
			disconnect();
			this->sockfd = sfd;
			this->ssl = ssl;
		}
	} catch (const BaseException &e) {
		throw;
	}
}

void Endpoint::setSSL(SSL *ssl) {
	if (ssl == this->ssl) {
		return;
	} else if (ssl && sslContext && sslContext->linked(ssl)) {
		disconnect();
		this->sockfd = SSLContext::getSocket(ssl);
		this->ssl = ssl;
	} else {
		throw Exception(EX_SECURITY);
	}
}

int Endpoint::releaseSocket() noexcept {
	auto tmp = sockfd;
	sockfd = -1;
	SSLContext::destroy(ssl);
	ssl = nullptr;
	return tmp;
}

SSL* Endpoint::releaseSSL() noexcept {
	if (ssl) {
		auto tmp = ssl;
		sockfd = -1;
		ssl = nullptr;
		return tmp;
	} else {
		return nullptr;
	}
}

int Endpoint::swapSocket(int sfd) {
	if (sfd == this->sockfd) {
		return sfd;
	} else if (!ssl || SSLContext::setSocket(ssl, sfd)) {
		auto tmp = sockfd;
		sockfd = sfd;
		return tmp;
	} else {
		throw Exception(EX_SECURITY);
	}
}

SSL* Endpoint::swapSSL(SSL *ssl) {
	if (ssl == this->ssl) {
		return ssl;
	} else if (ssl && this->ssl && sslContext && sslContext->linked(ssl)
			&& this->sockfd == SSLContext::getSocket(this->ssl)) {
		auto tmp = this->ssl;
		this->ssl = ssl;
		this->sockfd = SSLContext::getSocket(ssl);
		return tmp;
	} else {
		throw Exception(EX_SECURITY);
	}
}

void Endpoint::setTimeout(int input, int output) const {
	Network::setTimeout(sockfd, input, output);
}

void Endpoint::send(bool sign) {
	auto pki = sign ? getKeyPair() : nullptr;
	if (!ssl) {
		send(sockfd, *this, pki);
	} else {
		send(ssl, *this, pki);
	}
}

void Endpoint::receive(unsigned int seq, bool verify) {
	auto pki = verify ? getKeyPair() : nullptr;
	if (!ssl) {
		receive(sockfd, *this, seq, pki);
	} else {
		receive(ssl, *this, seq, pki);
	}
}

bool Endpoint::exchange(bool sign, bool verify) {
	send(sign);
	receive(header().getSequenceNumber(), verify);
	return (header().getStatus() == WH_AQLF_ACCEPTED);
}

void Endpoint::pong() {
	receive();
	MessageHeader::writeSource(buffer(), header().getDestination());
	MessageHeader::writeDestination(buffer(), header().getSource());
	MessageHeader::writeStatus(buffer(), WH_AQLF_ACCEPTED);
	send();
}

int Endpoint::connect(const NameInfo &ni, SocketAddress &sa, int timeout) {
	auto sfd = -1;
	try {
		if (!strcasecmp(ni.service, "unix")) {
			sfd = Network::unixConnect(ni.host, sa, true);
		} else {
			sfd = Network::connect(ni, sa, true);
		}
		Network::setTimeout(sfd, timeout, timeout);
	} catch (const BaseException &e) {
		if (sfd != -1) {
			Network::close(sfd);
		}
		throw;
	}
	return sfd;
}

void Endpoint::send(int sfd, Packet &packet, Trust *pki) {
	if (!packet.validate()) {
		throw Exception(EX_RANGE);
	} else if (!packet.sign(pki)) {
		throw Exception(EX_SECURITY);
	} else {
		Network::write(sfd, packet.buffer(), packet.header().getLength());
	}
}

void Endpoint::send(SSL *ssl, Packet &packet, Trust *pki) {
	if (!packet.validate()) {
		throw Exception(EX_RANGE);
	} else if (!packet.sign(pki)) {
		throw Exception(EX_SECURITY);
	} else {
		SSLContext::send(ssl, packet.buffer(), packet.header().getLength());
	}
}

void Endpoint::receive(int sfd, Packet &packet, unsigned int seq, Trust *pki) {
	packet.clear();
	do {
		//Receive the header
		Network::read(sfd, packet.buffer(), HLEN);

		//Prepare the header and the frame buffer
		if (!packet.unpackHeader()) {
			throw Exception(EX_RANGE);
		}

		//Receive the payload
		auto payloadLength = packet.header().getLength() - HLEN;
		Network::read(sfd, packet.payload(), payloadLength);
	} while (seq && (packet.header().getSequenceNumber() != seq));

	if (!packet.verify(pki)) {
		throw Exception(EX_SECURITY);
	}
}

void Endpoint::receive(SSL *ssl, Packet &packet, unsigned int seq, Trust *pki) {
	packet.clear();
	do {
		//Receive the header
		SSLContext::receive(ssl, packet.buffer(), HLEN);

		//Prepare the header and the frame buffer
		if (!packet.unpackHeader()) {
			throw Exception(EX_RANGE);
		}

		//Receive the payload
		auto payloadLength = packet.header().getLength() - HLEN;
		SSLContext::receive(ssl, packet.payload(), payloadLength);
	} while (seq && (packet.header().getSequenceNumber() != seq));

	if (!packet.verify(pki)) {
		throw Exception(EX_SECURITY);
	}
}

} /* namespace wanhive */
