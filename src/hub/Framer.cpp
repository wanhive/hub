/*
 * Framer.cpp
 *
 * Packet framer
 *
 *
 * Copyright (C) 2026 Amit Kumar (amitkriit@gmail.com)
 * This program is part of the Wanhive IoT Platform.
 * Check the COPYING file for the license.
 *
 */

#include "Framer.h"
#include "../base/ds/Twiddler.h"
#include <cstdint>
#include <cstring>

namespace wanhive {

Framer::Framer() noexcept {

}

Framer::~Framer() {

}

bool Framer::send(Sink<unsigned char> &sink, const Unit &unit) noexcept {
	auto length = unit.data.length;
	if ((length > MAX_PAYLOAD) || (length > 0 && !unit.data.base)) {
		return false;
	}

	const auto required = encodedLength(length + 4);
	if (sink.space() < required) {
		return false;
	}
	//-----------------------------------------------------------------
	auto raw = &out[MAX_FRAME];
	raw[0] = unit.meta[0];
	raw[1] = unit.meta[1];
	if (length > 0) {
		::memcpy(raw + 2, unit.data.base, length);
	}

	const auto crc = Twiddler::crc16(raw, 2 + length);
	raw[length + 2] = static_cast<unsigned char>((crc >> 8) & 0xFF);
	raw[length + 3] = static_cast<unsigned char>(crc & 0xFF);
	length += 4;
	//-----------------------------------------------------------------
	auto bytes = Twiddler::cobsEncode(out, raw, length, (MAX_FRAME - 1));
	if (bytes == 0 || bytes >= required) {
		return false;
	}
	out[bytes++] = 0x00;
	//-----------------------------------------------------------------
	return sink.ingest(out, bytes) == bytes;
}

void Framer::receive(Source<unsigned char> &source) noexcept {
	unsigned char byte { };
	while (source.emit(byte)) {
		receive(byte);
	}
}

void Framer::reset(bool sync) noexcept {
	received = 0;
	discard = sync;
}

size_t Framer::encodedLength(size_t original) noexcept {
	constexpr size_t MAX_SRC = ((SIZE_MAX - 2) / 255 * 254);
	return (original <= MAX_SRC) ? (original + (original / 254) + 2) : 0;
}

size_t Framer::decodedLength(size_t original) noexcept {
	return original ? (original - 1) : 0;
}

void Framer::receive(unsigned char byte) noexcept {
	if (byte == 0x00) {
		if (!discard && (received > 0)) {
			decode();
		}
		reset(false);
	} else if (!discard) {
		if (received < (sizeof(in) - 1)) {
			in[received++] = byte;
		} else {
			reset(true);
		}
	}
}

void Framer::decode() noexcept {
	auto bytes = Twiddler::cobsDecode(in, received);
	// Minimum valid decoded frame: meta(2) + payload(0) + CRC16(2)
	if ((bytes < 4) || (bytes > MAX_RAW)) {
		return;
	}

	bytes -= 2;
	const uint16_t expected = (static_cast<uint16_t>(in[bytes]) << 8)
			| static_cast<uint16_t>(in[bytes + 1]);

	if (Twiddler::crc16(in, bytes) == expected) {
		bytes -= 2;
		const Unit unit { { in[0], in[1] },
				{ bytes ? (in + 2) : nullptr, bytes } };
		onFrame(unit);
	}
}

void Framer::onFrame(const Unit &unit) noexcept {

}

} /* namespace wanhive */
