/*
 * Hosts.cpp
 *
 * Hosts database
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

#include "Hosts.h"
#include "../base/Storage.h"
#include "../base/common/Exception.h"
#include <cstring>

namespace {
/*
 * Helper functions
 */
static void writeTuple(FILE *f, unsigned long long uid, const char *host,
		const char *service) noexcept {
	host = host ? host : "";
	service = service ? service : "";
	fprintf(f, "%llu\t%s\t%s\n", uid, host, service);
}

static void writeTuple(FILE *f, unsigned long long uid, const char *host,
		const char *service, int type) noexcept {
	host = host ? host : "";
	service = service ? service : "";
	fprintf(f, "%llu\t%s\t%s\t%d\n", uid, host, service, type);
}

static void writeHeading(FILE *f, int version) noexcept {
	if (version == 1) {
		fprintf(f, "# Revision: %d\n", version);
		fprintf(f, "# UID\tHOSTNAME\tSERVICE\tTYPE\n");
	}
}

}  // namespace

namespace wanhive {

Hosts::Hosts() noexcept {

}

Hosts::Hosts(const char *path, bool readOnly) {
	open(path, readOnly);
}

Hosts::~Hosts() {
	close();
}

void Hosts::open(const char *path, bool readOnly) {
	try {
		closeStatements();
		auto flags = readOnly ? SQLite::READ_ONLY : SQLite::RW_CREATE;
		SQLite::open(path, flags);
		if (!readOnly) {
			createTable();
		}
		prepareStatements();
	} catch (const BaseException &e) {
		close();
		throw;
	}
}

void Hosts::close() noexcept {
	closeStatements();
	SQLite::close();
}

void Hosts::load(const char *path) {
	if (Storage::testFile(path) != 1) {
		throw Exception(EX_RESOURCE);
	}

	auto f = Storage::open(path, "r");
	if (!f) {
		throw Exception(EX_ARGUMENT);
	}

	auto active = false;
	try {
		SQLite::transact(SQLiteStage::BEGIN);
		active = true;
		//-----------------------------------------------------------------
		char line[2048];
		char format[64];
		NameInfo ni { };
		snprintf(format, sizeof(format), " %%llu %%%zus %%%zus %%d ",
				(sizeof(ni.host) - 1), (sizeof(ni.service) - 1));
		while (fgets(line, sizeof(line), f)) {
			unsigned long long id = 0;
			ni.type = 0;
			if (sscanf(line, format, &id, ni.host, ni.service, &ni.type) < 3) {
				continue;
			} else if (put(id, ni) != 0) {
				throw Exception(EX_OPERATION);
			}
		}
		Storage::close(f);
		f = nullptr;
		//-----------------------------------------------------------------
		SQLite::transact(SQLiteStage::COMMIT);
		active = false;
	} catch (const BaseException &e) {
		if (f) {
			Storage::close(f);
		}
		if (active) {
			try {
				SQLite::transact(SQLiteStage::ROLLBACK);
			} catch (...) {
			}
		}
		throw;
	}
}

void Hosts::dump(const char *path, int version) {
	auto query = "SELECT uid, name, service, type FROM hosts ORDER BY uid ASC";
	auto stmt = SQLite::prepare(query);

	auto f = Storage::open(path, "w");
	if (!f) {
		SQLite::finalize(stmt);
		throw Exception(EX_ARGUMENT);
	}

	writeHeading(f, version);
	while (SQLite::step(stmt) == SQLITE_ROW) {
		auto id = (unsigned long long) SQLite::getLongInteger(stmt, 0);
		auto host = (const char*) SQLite::getText(stmt, 1);
		auto service = (const char*) SQLite::getText(stmt, 2);
		auto type = SQLite::getInteger(stmt, 3);
		if (version == 1) {
			writeTuple(f, id, host, service, type);
		} else {
			writeTuple(f, id, host, service);
		}
	}
	Storage::close(f);
	SQLite::finalize(stmt);
}

int Hosts::get(unsigned long long uid, NameInfo &ni) noexcept {
	if (!stmt.get) {
		return -1;
	}

	ni = { };
	int ret { };
	int z { };
	SQLite::bindLongInteger(stmt.get, 1, uid);
	if ((z = SQLite::step(stmt.get)) == SQLITE_ROW) {
		auto host = (const char*) SQLite::getText(stmt.get, 0);
		auto service = (const char*) SQLite::getText(stmt.get, 1);
		if (host && service) {
			strncpy(ni.host, host, sizeof(ni.host) - 1);
			strncpy(ni.service, service, sizeof(ni.service) - 1);
			ni.type = SQLite::getInteger(stmt.get, 2);
		} else {
			ret = -1;
		}
	} else if (z == SQLITE_DONE) {
		//No record found
		ret = 1;
	} else {
		ret = -1;
	}
	SQLite::reset(stmt.get);
	SQLite::unbind(stmt.get);
	return ret;
}

int Hosts::put(unsigned long long uid, const NameInfo &ni) noexcept {
	if (!stmt.put) {
		return -1;
	}

	int ret { };
	SQLite::bindLongInteger(stmt.put, 1, uid);
	SQLite::bindText(stmt.put, 2, ni.host, strlen(ni.host),
			SQLiteScope::STATIC);
	SQLite::bindText(stmt.put, 3, ni.service, strlen(ni.service),
			SQLiteScope::STATIC);
	SQLite::bindInteger(stmt.put, 4, ni.type);
	if (SQLite::step(stmt.put) != SQLITE_DONE) {
		ret = -1;
	}
	SQLite::reset(stmt.put);
	SQLite::unbind(stmt.put);
	return ret;
}

int Hosts::remove(unsigned long long uid) noexcept {
	if (!stmt.remove) {
		return -1;
	}

	int ret { };
	SQLite::bindLongInteger(stmt.remove, 1, uid);
	if (SQLite::step(stmt.remove) != SQLITE_DONE) {
		ret = -1;
	}
	SQLite::reset(stmt.remove);
	SQLite::unbind(stmt.remove);
	return ret;
}

int Hosts::list(unsigned long long uids[], unsigned int &count,
		int type) noexcept {
	if (count == 0) {
		return 0;
	}

	if (!uids || !stmt.list) {
		count = 0;
		return -1;
	}

	SQLite::bindInteger(stmt.list, 1, type);
	SQLite::bindInteger(stmt.list, 2, count);
	unsigned int x { };
	int z { };
	while ((x < count) && ((z = SQLite::step(stmt.list)) == SQLITE_ROW)) {
		uids[x++] = SQLite::getLongInteger(stmt.list, 0);
	}
	SQLite::reset(stmt.list);
	SQLite::unbind(stmt.list);
	count = x;
	if (z == SQLITE_ROW || z == SQLITE_DONE) {
		return 0;
	} else {
		return -1;
	}
}

void Hosts::dummy(const char *path, int version) {
	auto f = Storage::open(path, "w");
	if (f) {
		auto host = "127.0.0.1";
		char service[32];
		writeHeading(f, version);
		for (unsigned long long id = 0; id < 256; id++) {
			unsigned int port = (9001 + id);
			snprintf(service, sizeof(service), "%d", port);
			if (version == 1) {
				writeTuple(f, id, host, service, 0);
			} else {
				writeTuple(f, id, host, service);
			}
		}
		Storage::close(f);
	} else {
		throw Exception(EX_ARGUMENT);
	}
}

void Hosts::createTable() {
	auto tq = "CREATE TABLE IF NOT EXISTS hosts ("
			"uid INTEGER NOT NULL UNIQUE ON CONFLICT REPLACE,"
			"name TEXT NOT NULL DEFAULT '127.0.0.1',"
			"service TEXT NOT NULL DEFAULT '9000',"
			"type INTEGER NOT NULL DEFAULT 0)";
	SQLite::execute(tq);
}

void Hosts::prepareStatements() {
	auto iq = "INSERT INTO hosts (uid, name, service, type) VALUES (?,?,?,?)";
	auto sq = "SELECT name, service, type FROM hosts WHERE uid=?";
	auto dq = "DELETE FROM hosts WHERE uid=?";
	auto lq = "SELECT uid FROM hosts WHERE type=? ORDER BY RANDOM() LIMIT ?";

	try {
		closeStatements();
		stmt.put = SQLite::prepare(iq);
		stmt.get = SQLite::prepare(sq);
		stmt.remove = SQLite::prepare(dq);
		stmt.list = SQLite::prepare(lq);
		resetStatements();
	} catch (...) {
		closeStatements();
		throw Exception(EX_OPERATION);
	}
}

void Hosts::resetStatements() noexcept {
	SQLite::reset(stmt.put);
	SQLite::unbind(stmt.put);
	SQLite::reset(stmt.get);
	SQLite::unbind(stmt.get);
	SQLite::reset(stmt.remove);
	SQLite::unbind(stmt.remove);
	SQLite::reset(stmt.list);
	SQLite::unbind(stmt.list);
}

void Hosts::closeStatements() noexcept {
	SQLite::finalize(stmt.put);
	SQLite::finalize(stmt.get);
	SQLite::finalize(stmt.remove);
	SQLite::finalize(stmt.list);
	stmt = { nullptr, nullptr, nullptr, nullptr };
}

} /* namespace wanhive */
