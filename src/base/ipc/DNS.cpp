/*
 * DNS.cpp
 *
 * Domain name resolution and reverse lookup
 *
 *
 * Copyright (C) 2021 Amit Kumar (amitkriit@gmail.com)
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

#include "DNS.h"
#include "NetworkAddressException.h"
#include <cstring>

namespace wanhive {

DNS::DNS() noexcept {

}

DNS::DNS(const char *node, const char *service, const SocketTraits *traits) {
	lookup(node, service, traits);
}

DNS::~DNS() {
	clear();
}

void DNS::lookup(const char *node, const char *service,
		const SocketTraits *traits) {
	clear();
	addrinfo info { };
	addrinfo *hints { };
	if (traits) {
		info.ai_flags = traits->flags;
		info.ai_family = traits->domain;
		info.ai_socktype = traits->type;
		info.ai_protocol = traits->protocol;
		hints = &info;
	}

	auto s = ::getaddrinfo(node, service, hints, &result);
	if (s == 0) {
		rewind();
	} else {
		throw NetworkAddressException(s);
	}
}

const addrinfo* DNS::next() noexcept {
	if (index) {
		auto ret = index;
		index = index->ai_next;
		return ret;
	} else {
		return nullptr;
	}
}

void DNS::rewind() noexcept {
	index = result;
}

void DNS::clear() noexcept {
	::freeaddrinfo(result);
	result = nullptr;
	index = nullptr;
}

void DNS::getTraits(const addrinfo *info, SocketTraits &traits) noexcept {
	if (info) {
		traits.domain = info->ai_family;
		traits.type = info->ai_socktype;
		traits.protocol = info->ai_protocol;
		traits.flags = 0;
	} else {
		traits = { };
	}
}

void DNS::getAddress(const addrinfo *info, SocketAddress &sa) noexcept {
	if (info && info->ai_addr && info->ai_addrlen <= sizeof(sa.address)) {
		::memcpy(&sa.address, info->ai_addr, info->ai_addrlen);
		sa.length = info->ai_addrlen;
	} else {
		sa = { };
	}
}

void DNS::reverse(const SocketAddress &sa, NameInfo &ni, int flags) {
	auto s = ::getnameinfo((const sockaddr*) &sa.address, sa.length, ni.host,
			sizeof(ni.host), ni.service, sizeof(ni.service), flags);
	if (s) {
		throw NetworkAddressException(s);
	}
}

} /* namespace wanhive */
