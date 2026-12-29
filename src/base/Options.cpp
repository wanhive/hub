/*
 * Options.cpp
 *
 * Configuration management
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

#include "Options.h"
#include "Storage.h"
#include "Timer.h"
#include "common/Exception.h"
#include "common/Memory.h"
#include "ds/Twiddler.h"
#include <openssl/crypto.h>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace {

constexpr const char SECTION_REGEX[] = "[ %63[A-Za-z0-9_-] ]%n";
constexpr const char KEY_VALUE_REGEX[] = "%31[^= ] = %223[^\n]";

bool isValidSection(const char *s) noexcept {
	if (!s) {
		return false;
	}
	size_t len = 0;
	for (; s[len]; ++len) {
		auto c = static_cast<unsigned char>(s[len]);
		if (!std::isalnum(c) && c != '_' && c != '-') {
			return false;
		}
	}
	return len < wanhive::Options::MAX_SECTION_LEN;
}

bool isValidOption(const char *s) noexcept {
	if (!s || !s[0]) {
		return false;
	}
	size_t len = 0;
	for (; s[len]; ++len) {
		auto c = static_cast<unsigned char>(s[len]);
		if (c == '=' || std::isspace(c)) {
			return false;
		}
	}
	return len < wanhive::Options::MAX_KEY_LEN;
}

bool isValidValue(const char *s) noexcept {
	if (!s || !s[0]) {
		return false;
	}
	auto len = std::strlen(s);
	if (len >= wanhive::Options::MAX_VALUE_LEN) {
		return false;
	}
	if (std::isspace(static_cast<unsigned char>(s[0]))
			|| std::isspace(static_cast<unsigned char>(s[len - 1]))) {
		return false;
	}
	for (size_t i = 0; i < len; ++i) {
		if (s[i] == '\n' || s[i] == '\r') {
			return false;
		}
	}
	return true;
}

} // namespace

namespace wanhive {

Options::Options() noexcept {

}

Options::Options(const char *filename) {
	if (!load(filename)) {
		clear();
		throw Exception(EX_OPERATION);
	}
}

Options::~Options() {
	clear();
}

void Options::clear() noexcept {
	for (unsigned int i = 0; i < data.nSections; ++i) {
		if (data.sections[i].entries) {
			OPENSSL_cleanse(data.sections[i].entries,
					sizeof(Entry) * data.sections[i].capacity);
			free(data.sections[i].entries);
		}
	}
	free(data.sections);
	data = { };
}

bool Options::load(const char *filename, size_t *count) noexcept {
	char buffer[MAX_LINE_LEN * 2] { };
	char section[MAX_SECTION_LEN] { };
	char key[MAX_KEY_LEN] { };
	char value[MAX_VALUE_LEN] { };

	auto success { true };
	auto dirty = data.status; //Back-up
	size_t rows { }; //Processed rows count

	if (Storage::testFile(filename) != 1) {
		return false;
	}

	auto fp = Storage::open(filename, "r");
	if (fp == nullptr) {
		return false;
	}

	section[0] = '\0';	//Default section name
	//-----------------------------------------------------------------
	while (fgets(buffer, sizeof(buffer), fp)) {
		rows++;
		key[0] = '\0';
		value[0] = '\0';
		size_t eol { };
		auto line = Twiddler::trim(buffer, eol);
		if (eol >= MAX_LINE_LEN) {
			success = false;
			break;
		} else if (line[0] == '#' || line[0] == '%' || line[0] == '!'
				|| line[0] == ';' || line[0] == '\0') {
			//Skip comment/empty line
			continue;
		} else if (line[0] == '[') {
			section[0] = '\0';
			int consumed = 0;
			if (strcmp(line, "[]") == 0
					|| (sscanf(line, SECTION_REGEX, section, &consumed) == 1
							&& static_cast<size_t>(consumed) == eol)) {
				continue;
			} else {
				success = false;
				break;
			}
		} else if ((sscanf(line, KEY_VALUE_REGEX, key, value) == 2)
				&& setString(section, key, value)) {
			//Success
			continue;
		} else {
			success = false;
			break;
		}
	}
	//-----------------------------------------------------------------
	//Close the file
	if (Storage::close(fp)) {
		success = false;
	}

	//Return the number of rows processed so far
	if (count) {
		*count = rows;
	}

	//Restore the dirty flag
	data.status = dirty;
	return success;
}

bool Options::store(const char *filename) noexcept {
	if (!filename) {
		data.status = -1;
		return false;
	}

	FILE *fp { };
	auto success { true };

	if ((fp = Storage::open(filename, "w"))) {
		auto base = strrchr(filename, Storage::PATH_SEPARATOR);
		success = print(fp, base ? (base + 1) : filename);
	} else {
		data.status = -1;
		return false;
	}

	if (Storage::close(fp)) {
		success = false;
	}

	if (success) {
		data.status = 0; //Success, changes have been committed to disk
	} else {
		data.status = -1;
	}
	return success;
}

bool Options::print(FILE *stream, const char *name) noexcept {
	if (!stream) {
		return false;
	}

	if (name) {
		char tf[64] { };
		Timer::print(tf, sizeof(tf));
		//Print the header
		if (fprintf(stream, "#Configuration %s auto-generated on %s\n", name,
				tf) < 0) {
			return false;
		}
	}

	//Print the sections and entries
	for (unsigned int i = 0; i < data.nSections; ++i) {
		auto sec = &data.sections[i];
		if (fprintf(stream, "\n#Section: %s\n[%s]\n", sec->name, sec->name)
				< 0) {
			return false;
		}

		//Print the entries
		for (unsigned int j = 0; j < sec->nEntries; ++j) {
			auto e = &sec->entries[j];
			if (fprintf(stream, "%s = %s\n", e->key, e->value) < 0) {
				return false;
			}
		}
	}
	return true;
}

bool Options::setString(const char *section, const char *option,
		const char *value) noexcept {
	if (isValidSection(section) && isValidOption(option)
			&& isValidValue(value)) {
		Section *s { };
		auto e = findEntry(section, option, &s);
		if (e == nullptr) {
			if (s == nullptr) {
				s = addSection(section);
			}
			e = addEntry(option, s);
		}
		if (strcmp(e->value, value)) {
			data.status = 1;
			memset(e->value, 0, MAX_VALUE_LEN);
			strcpy(e->value, value); // Safe: length already verified
		}
		return true;
	} else {
		return false;
	}
}

const char* Options::getString(const char *section, const char *option,
		const char *preset) const noexcept {
	if (section && option && option[0]) {
		auto entry = findEntry(section, option);
		if (entry) {
			return entry->value;
		} else {
			return preset;
		}
	} else {
		return preset;
	}
}

bool Options::setUnsigned(const char *section, const char *option,
		unsigned long long value, bool hex) noexcept {
	char s[128] { };
	snprintf(s, sizeof(s), hex ? "0x%llx" : "%llu", value);
	return setString(section, option, s);
}

unsigned long long Options::getUnsigned(const char *section, const char *option,
		unsigned long long preset) const noexcept {
	auto val = getString(section, option);
	if (!val || *val == '-' || *val == '\0') {
		return preset;
	}

	int base = (val[0] == '0' && (val[1] == 'x' || val[1] == 'X')) ? 16 : 10;
	errno = 0;
	char *end = nullptr;
	auto num = std::strtoull(val, &end, base);
	if (errno == ERANGE || end == val || *end != '\0') {
		return preset;
	}
	return num;
}

bool Options::setSigned(const char *section, const char *option,
		long long value, bool hex) noexcept {
	char s[128] { };
	if (hex) {
		if (value < 0) {
			// Avoid UB on LLONG_MIN negation
			unsigned long long mag = 0ULL
					- static_cast<unsigned long long>(value);
			snprintf(s, sizeof(s), "-0x%llx", mag);
		} else {
			snprintf(s, sizeof(s), "0x%llx",
					static_cast<unsigned long long>(value));
		}
	} else {
		snprintf(s, sizeof(s), "%lld", value);
	}
	return setString(section, option, s);
}

long long Options::getSigned(const char *section, const char *option,
		long long preset) const noexcept {
	auto val = getString(section, option);
	if (!val || *val == '\0') {
		return preset;
	}

	auto v = (val[0] == '-' || val[0] == '+') ? val + 1 : val;
	int base = (v[0] == '0' && (v[1] == 'x' || v[1] == 'X')) ? 16 : 10;
	errno = 0;
	char *end = nullptr;
	auto num = std::strtoll(val, &end, base);
	if (errno == ERANGE || end == val || *end != '\0') {
		return preset;
	}
	return num;
}

bool Options::setDecimal(const char *section, const char *option,
		double value) noexcept {
	if (!std::isfinite(value)) {
		return false;
	}
	char s[128] { };
	snprintf(s, sizeof(s), "%.15g", value);
	return setString(section, option, s);
}

double Options::getDecimal(const char *section, const char *option,
		double preset) const noexcept {
	auto val = getString(section, option);
	if (!val || *val == '\0') {
		return preset;
	}

	errno = 0;
	char *end = nullptr;
	auto num = std::strtod(val, &end);
	if (errno == ERANGE || end == val || *end != '\0' || !std::isfinite(num)) {
		return preset;
	}
	return num;
}

bool Options::setBoolean(const char *section, const char *option,
		bool value) noexcept {
	return setString(section, option, WH_BOOLF(value));
}

bool Options::getBoolean(const char *section, const char *option,
		bool preset) const noexcept {
	auto val = getString(section, option);
	if (!val) {
		return preset;
	} else if (strcasecmp("TRUE", val) == 0 || strcasecmp("YES", val) == 0
			|| strcasecmp("ON", val) == 0 || strcmp("1", val) == 0) {
		return true;
	} else if (strcasecmp("FALSE", val) == 0 || strcasecmp("NO", val) == 0
			|| strcasecmp("OFF", val) == 0 || strcmp("0", val) == 0) {
		return false;
	} else {
		return preset;
	}
}

char* Options::getPathName(const char *section, const char *option,
		const char *preset) const noexcept {
	return expand(getString(section, option, preset));
}

void Options::map(const char *section,
		int (&f)(const char *option, const char *value, void *arg),
		void *data) const {
	if (section) {
		auto sec = findSection(section);
		if (!sec) {
			return;
		}

		for (unsigned int i = 0; i < sec->nEntries; ++i) {
			if (f(sec->entries[i].key, sec->entries[i].value, data)) {
				break;
			}
		}
	}
}

unsigned int Options::sections() const noexcept {
	return data.nSections;
}

unsigned int Options::entries(const char *section) const noexcept {
	if (section) {
		auto sec = findSection(section);
		return sec ? sec->nEntries : 0;
	} else {
		return 0;
	}
}

bool Options::exists(const char *section, const char *option) const noexcept {
	if (section && option && option[0]) {
		return (findEntry(section, option) != nullptr);
	} else {
		return false;
	}
}

void Options::remove(const char *section, const char *option) noexcept {
	if (section && option && option[0]) {
		Section *sec { };
		auto entry = findEntry(section, option, &sec);

		if (!sec || !entry) {
			return;
		} else {
			auto lastIndex = sec->nEntries - 1;
			*entry = sec->entries[lastIndex];
			memset(&sec->entries[lastIndex], 0, sizeof(Entry));
			sec->nEntries -= 1;
			data.status = 1;
		}

		//If the array has become too sparse then fix it
		if (sec->capacity > 32 && sec->nEntries < (sec->capacity >> 2)) {
			Memory<Entry>::resize(sec->entries, sec->nEntries);
			sec->capacity = sec->nEntries;
		}
	}
}

void Options::remove(const char *section) noexcept {
	if (section) {
		auto sec = findSection(section);
		if (!sec) {
			return;
		}

		auto entries = sec->entries;
		auto lastIndex = data.nSections - 1;
		*sec = data.sections[lastIndex];
		memset(&data.sections[lastIndex], 0, sizeof(Section));
		free(entries);
		data.nSections -= 1;
		data.status = 1;

		//If the array has become too sparse then fix it
		if (data.capacity > 32 && data.nSections < (data.capacity >> 2)) {
			Memory<Section>::resize(data.sections, data.nSections);
			data.capacity = data.nSections;
		}
	}
}

int Options::getStatus() const noexcept {
	return data.status;
}

void Options::resetStatus() noexcept {
	data.status = 0;
}

char* Options::expand(const char *path) const noexcept {
	if (!path) {
		return nullptr;
	} else if (path[0] != '$') {
		return Storage::expand(path);
	}
	//-----------------------------------------------------------------
	char orig[PATH_MAX] { };
	strncpy(orig, path, sizeof(orig) - 1);
	//-----------------------------------------------------------------
	/*
	 * Resolve the postfix substring succeeding the first path separator
	 */
	size_t i { }; //Index of the first path separator or NUL terminator
	while (orig[i] && (orig[i] != Storage::PATH_SEPARATOR)) {
		i++;
	}

	auto postfix = "";	//Substring after the first path separator
	if (orig[i]) {
		orig[i] = '\0';	//Inject a NUL terminator to produce two substrings
		postfix = &orig[i + 1];
	}
	//-----------------------------------------------------------------
	/*
	 * Resolve the leading substring into prefix
	 */
	//Resolve using PATHS section inside configuration
	auto prefix = getString("PATHS", &orig[1]);
	//-----------------------------------------------------------------
	/*
	 * Expand into the full path
	 */
	if (!prefix) {
		//Restore the original string
		orig[i] = postfix[0] ? Storage::PATH_SEPARATOR : '\0';
		//Expand into the full path and return
		return Storage::expand(orig);
	} else {
		//1. Construct a string in the format: prefix/postfix
		auto prefixLen = strlen(prefix);
		auto postfixLen = strlen(postfix);
		if ((prefixLen + postfixLen) >= PATH_MAX) {
			return nullptr;
		}

		char result[PATH_MAX] { };
		memcpy(result, prefix, prefixLen);
		if (postfixLen
				&& (!prefixLen
						|| (prefix[prefixLen - 1] != Storage::PATH_SEPARATOR))) {
			//Inject a path separator if required
			result[prefixLen] = Storage::PATH_SEPARATOR;
			prefixLen += 1;
		}

		//2. Expand into the full path and return
		if ((prefixLen + postfixLen) < PATH_MAX) {
			memcpy(result + prefixLen, postfix, postfixLen);
			return Storage::expand(result);
		} else {
			return nullptr;
		}
	}
}

Options::Section* Options::findSection(const char *section) const noexcept {
	for (unsigned int i = 0; i < data.nSections; ++i) {
		if (strcmp(section, data.sections[i].name) == 0) {
			return &data.sections[i];
		}
	}
	return nullptr;
}

Options::Entry* Options::findEntry(const char *section, const char *key,
		Section **secP) const noexcept {
	auto sec = findSection(section);
	if (secP) {
		*secP = sec;
	}
	if (sec == nullptr) {
		return nullptr;
	}
	for (unsigned int i = 0; i < sec->nEntries; ++i) {
		if (0 == strcmp(key, sec->entries[i].key)) {
			return &sec->entries[i];
		}
	}
	return nullptr;
}

Options::Section* Options::addSection(const char *name) noexcept {
	Section section;
	memset(&section, 0, sizeof(section));
	strncpy(section.name, name, MAX_SECTION_LEN - 1);
	return Memory<Section>::append(data.sections, data.capacity, data.nSections,
			section);
}

Options::Entry* Options::addEntry(const char *name, Section *section) noexcept {
	Entry entry;
	memset(&entry, 0, sizeof(entry));
	strncpy(entry.key, name, MAX_KEY_LEN - 1);
	return Memory<Entry>::append(section->entries, section->capacity,
			section->nEntries, entry);
}

} /* namespace wanhive */
