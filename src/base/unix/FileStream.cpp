/*
 * FileStream.cpp
 *
 * File stream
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

#include "FileStream.h"
#include "SystemException.h"

namespace wanhive {

FileStream::FileStream() noexcept {

}

FileStream::FileStream(FILE *fp) noexcept :
		fp { fp } {
}

FileStream::FileStream(const char *path, const char *mode) {
	open(path, mode);
}

FileStream::FileStream(int fd, const char *mode) {
	open(fd, mode);
}

FileStream::~FileStream() {
	close();
}

FILE* FileStream::get() const noexcept {
	return this->fp;
}

void FileStream::set(FILE *fp) noexcept {
	if (fp != this->fp) {
		close();
		this->fp = fp;
	}
}

FILE* FileStream::release() noexcept {
	auto ret = fp;
	fp = nullptr;
	return ret;
}

bool FileStream::close() noexcept {
	if (fp) {
		auto status = ::fclose(fp);
		fp = nullptr;
		return (status == 0);
	} else {
		return true;
	}
}

void FileStream::open(const char *path, const char *mode) {
	auto fp = ::fopen(path, mode);
	if (!fp) {
		throw SystemException();
	} else {
		set(fp);
	}
}

void FileStream::open(int fd, const char *mode) {
	auto fp = ::fdopen(fd, mode);
	if (!fp) {
		throw SystemException();
	} else {
		set(fp);
	}
}

void FileStream::reopen(const char *path, const char *mode) {
	auto ret = ::freopen(path, mode, fp);
	if (!ret) {
		throw SystemException();
	}
}

} /* namespace wanhive */
