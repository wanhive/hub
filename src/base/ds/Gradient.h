/**
 * @file Gradient.h
 *
 * Heatmap generator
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

#ifndef WH_BASE_DS_GRADIENT_H_
#define WH_BASE_DS_GRADIENT_H_
#include "Spatial.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Heatmap generator
 * @ref https://www.andrewnoske.com/wiki/Code_-_heatmaps_and_color_gradients
 */
class Gradient {
public:
	/**
	 * Constructor: configures the color map.
	 * @param colored true for 7-color gradient, false for gray-scale
	 */
	Gradient(bool colored = true) noexcept;
	/**
	 * Destructor
	 */
	~Gradient();
	/**
	 * Maps a given value to it's corresponding color code.
	 * @param data normalized data in [0, 1] range
	 * @return generated color code
	 */
	RGB map(double data) const noexcept;
private:
	const bool _colored;
};

} /* namespace wanhive */

#endif /* WH_BASE_DS_GRADIENT_H_ */
