/*
 * Wiper.cpp
 *
 * Memory wiper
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

#include "Wiper.h"
#include <cstring>
#include <openssl/crypto.h>

namespace wanhive {

Wiper::Wiper() noexcept :
		type { WiperType::NORMAL } {

}

Wiper::Wiper(WiperType type) noexcept :
		type { type } {
}

Wiper::~Wiper() {

}

void Wiper::wipe(void *pointer, size_t size) const noexcept {
	if (pointer && size) {
		switch (type) {
		case WiperType::NORMAL:
			memset(pointer, 0, size);
			return;
		default:
			OPENSSL_cleanse(pointer, size);
			return;
		}
	}
}

void Wiper::wipe(Cache cache) const noexcept {
	wipe(cache.base, cache.length);
}

} /* namespace wanhive */
