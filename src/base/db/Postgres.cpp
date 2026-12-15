/*
 * Postgres.cpp
 *
 * PostgreSQL connection manager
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

#include "Postgres.h"
#include "../common/Exception.h"
#include <poll.h>
#include <cerrno>

namespace {

auto test(int fd, bool reading, int timeout) noexcept {
	if (fd < 0) {
		return wanhive::PGHealth::BAD;
	}

	pollfd pfd { fd, static_cast<short>(reading ? POLLIN : POLLOUT), 0 };
	auto ret = ::poll(&pfd, 1, timeout);

	if (ret > 0) {
		if (pfd.revents & (POLLERR | POLLNVAL)) {
			return wanhive::PGHealth::BAD;
		}
		return wanhive::PGHealth::OK;
	} else if (ret == 0 || errno == EINTR) {
		return wanhive::PGHealth::OK;
	} else {
		return wanhive::PGHealth::BAD;
	}
}

}  // namespace

namespace wanhive {

Postgres::Postgres() noexcept {

}

Postgres::~Postgres() {

}

PGconn* Postgres::connect(const PGInfo &info) noexcept {
	if (info.name) {
		return connect(info.name, info.blocking);
	} else {
		return connect(info.ctx.keys, info.ctx.values, info.ctx.expand,
				info.blocking);
	}
}

PGconn* Postgres::connect(const char *name, bool blocking) noexcept {
	if (!name) {
		return nullptr;
	}

	PGconn *conn { };
	if (blocking) {
		conn = PQconnectdb(name);
	} else {
		conn = PQconnectStart(name);
	}

	if (conn && PQstatus(conn) != CONNECTION_BAD) {
		return conn;
	} else {
		PQfinish(conn);
		return nullptr;
	}
}

PGconn* Postgres::connect(const char *const keys[], const char *const values[],
		bool expand, bool blocking) noexcept {
	if (!keys || !values) {
		return nullptr;
	}

	PGconn *conn { };
	if (blocking) {
		conn = PQconnectdbParams(keys, values, expand);
	} else {
		conn = PQconnectStartParams(keys, values, expand);
	}

	if (conn && PQstatus(conn) != CONNECTION_BAD) {
		return conn;
	} else {
		PQfinish(conn);
		return nullptr;
	}
}

PGHealth Postgres::health(const PGconn *conn) noexcept {
	if (!conn) {
		return PGHealth::BAD;
	}

	auto status = PQstatus(conn);
	switch (status) {
	case CONNECTION_OK:
		return PGHealth::READY;
	case CONNECTION_BAD:
		return PGHealth::BAD;
	default:
		return PGHealth::OK;
	}
}

void Postgres::disconnect(PGconn *conn) noexcept {
	PQfinish(conn);
}

bool Postgres::reconnect(PGconn *conn, bool blocking) noexcept {
	if (!conn) {
		return false;
	}

	if (blocking) {
		PQreset(conn);
		return (PQstatus(conn) != CONNECTION_BAD);
	} else {
		return (PQresetStart(conn) != 0);
	}
}

bool Postgres::ping(const PGInfo &info) noexcept {
	if (info.name) {
		return ping(info.name);
	} else {
		return ping(info.ctx.keys, info.ctx.values, info.ctx.expand);
	}
}

bool Postgres::ping(const char *name) noexcept {
	if (name) {
		return PQping(name) == PQPING_OK;
	} else {
		return false;
	}
}

bool Postgres::ping(const char *const keys[], const char *const values[],
		bool expand) noexcept {
	if (keys && values) {
		return PQpingParams(keys, values, expand) == PQPING_OK;
	} else {
		return false;
	}
}

PGHealth Postgres::poll(PGconn *conn, PGPoll type, int timeout) noexcept {
	if (!conn) {
		return PGHealth::BAD;
	}

	PostgresPollingStatusType status;
	if (type == PGPoll::CONNECT) {
		status = PQconnectPoll(conn);
	} else {
		status = PQresetPoll(conn);
	}

	switch (status) {
	case PGRES_POLLING_OK:
		return PGHealth::READY;
	case PGRES_POLLING_READING:
		return test(PQsocket(conn), true, timeout);
	case PGRES_POLLING_WRITING:
		return test(PQsocket(conn), false, timeout);
	default:
		return PGHealth::BAD;
	}
}

} /* namespace wanhive */
