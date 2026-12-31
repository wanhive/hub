/**
 * @file Pooled.h
 *
 * Object pool implementation
 *
 *
 * Copyright (C) 2022 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_DS_POOLED_H_
#define WH_BASE_DS_POOLED_H_
#include "MemoryPool.h"
#include "../common/Exception.h"
#include "../common/NonCopyable.h"
#include <cstddef>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Object pool.
 * @tparam X storage type
 */
template<typename X> class Pooled: private NonCopyable {
protected:
	/**
	 * Constructor: prevents dynamic array creation.
	 * @param c ignored
	 */
	Pooled(char c) noexcept;
	/**
	 * Destructor
	 */
	~Pooled() = default;
public:
	/**
	 * Initializes the object pool.
	 * @param count number of objects
	 */
	static void initPool(unsigned int count);
	/**
	 * Destroys the object pool.
	 */
	static void destroyPool();
	/**
	 * Returns the capacity.
	 * @return pool's capacity
	 */
	static unsigned int poolSize() noexcept;
	/**
	 * Returns the number of objects currently allocated.
	 * @return allocated objects count
	 */
	static unsigned int allocated() noexcept;
	/**
	 * Returns the number of additional objects which can be allocated.
	 * @return unallocated objects count
	 */
	static unsigned int unallocated() noexcept;
protected:
	/**
	 * The new operator that works with the preallocated memory pool.
	 * @param size object's size
	 */
	void* operator new(size_t size) noexcept;
	/**
	 * The delete operator that works with the preallocated memory pool.
	 * @param p object's pointer
	 */
	void operator delete(void *p);
private:
	static MemoryPool pool;
};

} /* namespace wanhive */

template<typename X>
wanhive::MemoryPool wanhive::Pooled<X>::pool;

template<typename X>
wanhive::Pooled<X>::Pooled(char c) noexcept {
	static_assert((alignof(X) <= alignof(max_align_t)));
}

template<typename X>
void wanhive::Pooled<X>::initPool(unsigned int count) {
	static_assert((alignof(X) <= alignof(max_align_t)));
	pool.initialize(sizeof(X), count);
}

template<typename X>
void wanhive::Pooled<X>::destroyPool() {
	static_assert((alignof(X) <= alignof(max_align_t)));
	if (pool.destroy() != 0) {
		throw Exception(EX_STATE);
	}
}

template<typename X>
unsigned int wanhive::Pooled<X>::poolSize() noexcept {
	static_assert((alignof(X) <= alignof(max_align_t)));
	return pool.capacity();
}

template<typename X>
unsigned int wanhive::Pooled<X>::allocated() noexcept {
	static_assert((alignof(X) <= alignof(max_align_t)));
	return pool.allocated();
}

template<typename X>
unsigned int wanhive::Pooled<X>::unallocated() noexcept {
	static_assert((alignof(X) <= alignof(max_align_t)));
	return poolSize() - allocated();
}

template<typename X>
void* wanhive::Pooled<X>::operator new(size_t size) noexcept {
	static_assert((alignof(X) <= alignof(max_align_t)));
	if (size == sizeof(X)) {
		return pool.allocate();
	} else {
		return nullptr;
	}
}

template<typename X>
void wanhive::Pooled<X>::operator delete(void *p) {
	static_assert((alignof(X) <= alignof(max_align_t)));
	pool.deallocate(p);
}

#endif /* WH_BASE_DS_POOLED_H_ */
