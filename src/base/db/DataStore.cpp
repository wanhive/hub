/*
 * DataStore.cpp
 *
 * Structured data repository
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

#include "DataStore.h"
#include "../common/Exception.h"

namespace wanhive {

DataStore::DataStore() noexcept {

}

DataStore::DataStore(const DBInfo &info) {
	open(info);
}

DataStore::~DataStore() {
	close();
}

void DataStore::open(const DBInfo &info) {
	close();
	db.conn = Postgres::connect(info);
	if (!db.conn) {
		throw Exception(EX_RESOURCE);
	}
}

void DataStore::reset(bool blocking) {
	db.poll = PGPoll::RESET;
	if (!Postgres::reconnect(db.conn, blocking)) {
		throw Exception(EX_RESOURCE);
	}
}

void DataStore::close() noexcept {
	Postgres::disconnect(db.conn);
	db = { PGPoll::CONNECT, nullptr };
}

bool DataStore::poll(int timeout) {
	auto status = Postgres::poll(db.conn, db.poll, timeout);
	switch (status) {
	case PGHealth::READY:
		return true;
	case PGHealth::OK:
		return false;
	default:
		throw Exception(EX_RESOURCE);
	}
}

DBHealth DataStore::health() const noexcept {
	return Postgres::health(db.conn);
}

bool DataStore::ping(const DBInfo &info) noexcept {
	return Postgres::ping(info);
}

PGconn* DataStore::connection() const noexcept {
	return db.conn;
}

} /* namespace wanhive */
