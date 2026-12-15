/**
 * @file Postgres.h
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

#ifndef WH_BASE_DB_POSTGRES_H_
#define WH_BASE_DB_POSTGRES_H_
#include "../common/NonCopyable.h"
#include <postgresql/libpq-fe.h>

/*! @namespace wanhive */
namespace wanhive {
/**
 * Connection parameters.
 */
struct PGInfo {
	/*! Connection parameters as nul-terminated string */
	const char *name { nullptr };
	/*! Connection parameters as keywords and values */
	struct {
		/*! NULL-terminated keywords */
		const char *keys[64] { };
		/*! NULL-terminated values */
		const char *values[64] { };
		/*! Controls 'dbname' parameter's expansion */
		bool expand { false };
	} ctx;
	/*! Controls blocking/non-blocking operation */
	bool blocking { true };
};

/**
 * Connection health.
 */
enum class PGHealth {
	BAD, /**< Failed or invalid connection */
	OK, /**< Connection in progress */
	READY, /**< Ready to use */
};

/**
 * Polling type.
 */
enum class PGPoll {
	CONNECT,/**< New connection attempt */
	RESET /**< Reset attempt */
};

/**
 * PostgreSQL connection manager
 * @ref https://www.postgresql.org/docs/current/libpq.html
 */
class Postgres: private NonCopyable {
public:
	/**
	 * Constructor
	 */
	Postgres() noexcept;
	/**
	 * Destructor
	 */
	~Postgres();
	/**
	 * Opens a new database connection.
	 * @param info connection parameters
	 * @return database connection (nullptr on error)
	 */
	static PGconn* connect(const PGInfo &info) noexcept;
	/**
	 * Opens a new database connection.
	 * @param name connection parameters string
	 * @param blocking true for blocking operation, false otherwise
	 * @return database connection (nullptr on error)
	 */
	static PGconn* connect(const char *name, bool blocking) noexcept;
	/**
	 * Opens a new database connection.
	 * @param keys null terminated array of keywords
	 * @param values null terminated array of values
	 * @param expand true to expand the 'dbname' keyword, false otherwise
	 * @param blocking true for blocking operation, false otherwise
	 * @return database connection (nullptr on error)
	 */
	static PGconn* connect(const char *const keys[], const char *const values[],
			bool expand, bool blocking) noexcept;
	/**
	 * Reads database connection's health.
	 * @param conn database connection
	 * @return health code
	 */
	static PGHealth health(const PGconn *conn) noexcept;
	/**
	 * Closes a database connection and frees its resources. A closed connection
	 * should never be reused. This function is nullptr-safe.
	 * @param conn database connection
	 */
	static void disconnect(PGconn *conn) noexcept;
	/**
	 * Attempts to re-establish a database connection.
	 * @param conn database connection
	 * @param blocking true for blocking operation, false otherwise
	 * @return true on success, false on error
	 */
	static bool reconnect(PGconn *conn, bool blocking) noexcept;
	/**
	 * Checks connection parameters and database server's status.
	 * @param info connection parameters
	 * @return true if connection accepted, false otherwise
	 */
	static bool ping(const PGInfo &info) noexcept;
	/**
	 * Checks connection parameters and database server's status.
	 * @param name connection parameters string
	 * @return true if connection accepted, false otherwise
	 */
	static bool ping(const char *name) noexcept;
	/**
	 * Checks connection parameters and database server's status.
	 * @param keys null terminated array of keywords
	 * @param values null terminated array of values
	 * @param expand true to expand the 'dbname' keyword, false otherwise
	 * @return true if connection accepted, false otherwise
	 */
	static bool ping(const char *const keys[], const char *const values[],
			bool expand) noexcept;
	/**
	 * Polls database connection's status.
	 * @param conn database connection
	 * @param type polling type
	 * @param timeout wait period in milliseconds. Set to -1 (default) to block
	 * indefinitely, set to zero (0) for non-blocking operation.
	 * @return health code
	 */
	static PGHealth poll(PGconn *conn, PGPoll type, int timeout = -1) noexcept;
};

} /* namespace wanhive */

#endif /* WH_BASE_DB_POSTGRES_H_ */
