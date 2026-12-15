/**
 * @file Spatial.h
 *
 * Common spatial data types
 *
 *
 * Copyright (C) 2025 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_BASE_DS_SPATIAL_H_
#define WH_BASE_DS_SPATIAL_H_

/*! @namespace wanhive */
namespace wanhive {
/**
 * Two dimensional planar data type.
 * @tparam T component type
 */
template<typename T> struct Planar {
	/*! X component */
	T x;
	/*! Y component */
	T y;
};

/**
 * Three-dimensional spatial data type.
 * @tparam T component type
 */
template<typename T> struct Spatial {
	/*! X component */
	T x;
	/*! Y component */
	T y;
	/*! Z component */
	T z;
};

/**
 * Square or cubic grid element.
 * @tparam T component type
 */
template<typename T> struct Cell {
	/*! Cell's breadth */
	T size;
	/*! Cell's border */
	T edge;
};

/**
 * RGB (additive) color model.
 */
struct RGB {
	/*! Red channel */
	unsigned char red;
	/*! Green channel */
	unsigned char green;
	/*! Blue channel */
	unsigned char blue;
};

/**
 * Cyclic function's period.
 */
struct Period {
	/*! Initial expiration (delay) */
	unsigned int once;
	/*! Regular repetition interval */
	unsigned int interval;
};

/**
 * Commonly used metric prefixes.
 */
struct Scale {
	/*! Metric prefix Nano- */
	constexpr static long NANO = 1000000000L;
	/*! Metric prefix Micro- */
	constexpr static long MICRO = 1000000L;
	/*! Metric prefix Milli- */
	constexpr static long MILLI = 1000L;
	/*! Nano- in Micro- */
	constexpr static long NANO_IN_MICRO = (NANO / MICRO);
	/*! Nano- in Milli- */
	constexpr static long NANO_IN_MILLI = (NANO / MILLI);
	/*! Micro- in Milli- */
	constexpr static long MICRO_IN_MILLI = (MICRO / MILLI);
};

} /* namespace wanhive */

#endif /* WH_BASE_DS_SPATIAL_H_ */
