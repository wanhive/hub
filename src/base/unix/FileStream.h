/**
 * @file FileStream.h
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

#ifndef WH_BASE_UNIX_FILESTREAM_H_
#define WH_BASE_UNIX_FILESTREAM_H_
#include "../common/NonCopyable.h"
#include <cstdio>

/*! @namespace wanhive */
namespace wanhive {
/**
 * File stream
 */
class FileStream: private NonCopyable {
public:
	/**
	 * Default constructor: creates an empty object.
	 */
	FileStream() noexcept;
	/**
	 * Constructor: assigns a stream.
	 * @param fp stream pointer
	 */
	FileStream(FILE *fp) noexcept;
	/**
	 * Constructor: opens a stream.
	 * @param path file's pathname
	 * @param mode mode string
	 */
	FileStream(const char *path, const char *mode);
	/**
	 * Constructor: opens a stream.
	 * @param fd file descriptor
	 * @param mode mode string
	 */
	FileStream(int fd, const char *mode);
	/**
	 * Destructor: closes the stream.
	 */
	~FileStream();
	//-----------------------------------------------------------------
	/**
	 * Returns the managed stream.
	 * @return stream pointer
	 */
	FILE* get() const noexcept;
	/**
	 * Replaces the managed stream (closes the previously managed stream).
	 * @param fp new stream's pointer
	 */
	void set(FILE *fp) noexcept;
	/**
	 * Returns the managed stream and releases its ownership.
	 * @return stream pointer
	 */
	FILE* release() noexcept;
	/**
	 * Wrapper for fclose(3): flushes and closes the managed stream.
	 * @return true on success, false on error
	 */
	bool close() noexcept;
	//-----------------------------------------------------------------
	/**
	 * Wrapper for fopen(3): opens a file stream.
	 * @param path file's pathname
	 * @param mode mode string
	 */
	void open(const char *path, const char *mode);
	/**
	 * Wrapper for fdopen(3): associates the stream with the given descriptor.
	 * @param fd file descriptor
	 * @param mode mode string
	 */
	void open(int fd, const char *mode);
	/**
	 * Wrapper for freopen(3): reopens the managed stream.
	 * @param path file's pathname
	 * @param mode mode string
	 */
	void reopen(const char *path, const char *mode);
private:
	FILE *fp { };
};

} /* namespace wanhive */

#endif /* WH_BASE_UNIX_FILESTREAM_H_ */
