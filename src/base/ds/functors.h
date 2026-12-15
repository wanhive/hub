/**
 * @file functors.h
 *
 * Functors for common data structure operations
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

#ifndef WH_BASE_DS_FUNCTORS_H_
#define WH_BASE_DS_FUNCTORS_H_
#include <cstring>

/*! @namespace wanhive */
namespace wanhive {
//-----------------------------------------------------------------
/**
 * Default hash functors
 */
struct wh_hash_fn {
	unsigned int operator()(int key) const noexcept {
		return static_cast<unsigned int>(key);
	}

	unsigned int operator()(unsigned int key) const noexcept {
		return key;
	}

	unsigned int operator()(unsigned long key) const noexcept {
		if constexpr (sizeof(unsigned long) > 4) {
			return operator()((unsigned long long) key);
		} else {
			return key;
		}
	}

	unsigned int operator()(unsigned long long key) const noexcept {
		return static_cast<unsigned int>(key >> 33 ^ key ^ key << 11);
	}

	unsigned int operator()(const void *p) const noexcept {
		return operator()((unsigned long long) p);
	}

	unsigned int operator()(const char *s) const noexcept {
		//AC X31 HASH: <s> should not be nullptr
		unsigned int h = *s;
		if (h) {
			for (++s; *s; ++s) {
				h = (h << 5) - h + *s;
			}
		}
		return h;
	}
};
//-----------------------------------------------------------------
/**
 * Default equality test functors
 */
struct wh_eq_fn {
	bool operator()(int a, int b) const noexcept {
		return a == b;
	}

	bool operator()(unsigned int a, unsigned int b) const noexcept {
		return a == b;
	}

	bool operator()(unsigned long a, unsigned long b) const noexcept {
		return a == b;
	}

	bool operator()(unsigned long long a, unsigned long long b) const noexcept {
		return a == b;
	}

	bool operator()(const void *a, const void *b) const noexcept {
		return a == b;
	}

	bool operator()(const char *a, const char *b) const noexcept {
		return strcmp(a, b) == 0;
	}
};
//-----------------------------------------------------------------
/**
 * Default less-than order functors
 */
struct wh_lt_fn {
	bool operator()(int a, int b) const noexcept {
		return a < b;
	}

	bool operator()(unsigned int a, unsigned int b) const noexcept {
		return a < b;
	}

	bool operator()(unsigned long a, unsigned long b) const noexcept {
		return a < b;
	}

	bool operator()(unsigned long long a, unsigned long long b) const noexcept {
		return a < b;
	}

	bool operator()(const void *a, const void *b) const noexcept {
		return a < b;
	}

	bool operator()(const char *a, const char *b) const noexcept {
		return strcmp(a, b) < 0;
	}
};
//-----------------------------------------------------------------
/**
 * Default greater-than order functors
 */
struct wh_gt_fn {
	bool operator()(int a, int b) const noexcept {
		return a > b;
	}

	bool operator()(unsigned int a, unsigned int b) const noexcept {
		return a > b;
	}

	bool operator()(unsigned long a, unsigned long b) const noexcept {
		return a > b;
	}

	bool operator()(unsigned long long a, unsigned long long b) const noexcept {
		return a > b;
	}

	bool operator()(const void *a, const void *b) const noexcept {
		return a > b;
	}

	bool operator()(const char *a, const char *b) const noexcept {
		return strcmp(a, b) > 0;
	}
};

}  // namespace wanhive

#endif /* WH_BASE_DS_FUNCTORS_H_ */
