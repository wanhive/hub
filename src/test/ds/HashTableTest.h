/*
 * HashTableTest.h
 *
 * Hash table test routines
 *
 *
 * Copyright (C) 2019 Wanhive Systems Private Limited (info@wanhive.com)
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

#ifndef WH_TEST_DS_HASHTABLETEST_H_
#define WH_TEST_DS_HASHTABLETEST_H_

/*! @namespace wanhive */
namespace wanhive {

class HashTableTest {
public:
	HashTableTest(unsigned int count = 5000000) noexcept;
	~HashTableTest();
	void execute() noexcept;
private:
	void initData() noexcept;
	void destroyData() noexcept;
	void intTest() noexcept;
	void strTest() noexcept;
	void packedTest() noexcept;
private:
	unsigned int dataSize;
	unsigned *intData;
	char **strData;
};

} /* namespace wanhive */

#endif /* WH_TEST_DS_HASHTABLETEST_H_ */
