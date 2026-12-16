/*
 * Gradient.cpp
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

#include "Gradient.h"
#include <cmath>

namespace {

wanhive::RGB grayscale(double data) noexcept {
	if (std::isnan(data) || data <= 0.0) {
		return {0, 0, 0};
	} else if (data >= 1.0) {
		return {255, 255, 255};
	} else {
		auto value = static_cast<unsigned char>(data * 255.0 + 0.5);
		return {value, value, value};
	}
}

wanhive::RGB colored(double data) noexcept {
	static constexpr unsigned NUM_COLORS = 7;
	static constexpr double colors[NUM_COLORS][3] = { { 0, 0, 0 }, { 0, 0, 1 },
			{ 0, 1, 1 }, { 0, 1, 0 }, { 1, 1, 0 }, { 1, 0, 0 }, { 1, 1, 1 } };

	unsigned idx1 { 0 };
	unsigned idx2 { 0 };
	double fractBetween { 0 };

	if (std::isnan(data) || data <= 0.0) {
		idx1 = idx2 = 0;
	} else if (data >= 1.0) {
		idx1 = idx2 = NUM_COLORS - 1;
	} else {
		data = data * (NUM_COLORS - 1);
		idx1 = static_cast<unsigned>(data);
		if (idx1 >= NUM_COLORS - 1) {
			idx1 = idx2 = NUM_COLORS - 1;
			fractBetween = 0.0;
		} else {
			idx2 = idx1 + 1;
			fractBetween = data - idx1;
		}
	}

	auto red = (colors[idx2][0] - colors[idx1][0]) * fractBetween
			+ colors[idx1][0];
	auto green = (colors[idx2][1] - colors[idx1][1]) * fractBetween
			+ colors[idx1][1];
	auto blue = (colors[idx2][2] - colors[idx1][2]) * fractBetween
			+ colors[idx1][2];

	wanhive::RGB rgb;
	rgb.red = static_cast<unsigned char>(red * 255.0 + 0.5);
	rgb.green = static_cast<unsigned char>(green * 255.0 + 0.5);
	rgb.blue = static_cast<unsigned char>(blue * 255.0 + 0.5);
	return rgb;
}

}  // namespace

namespace wanhive {

Gradient::Gradient(bool colored) noexcept :
		_colored { colored } {

}

Gradient::~Gradient() {

}

RGB Gradient::map(double data) const noexcept {
	if (_colored) {
		return colored(data);
	} else {
		return grayscale(data);
	}
}

} /* namespace wanhive */
