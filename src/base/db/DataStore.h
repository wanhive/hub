/**
 * @file DataStore.h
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

#ifndef WH_BASE_DB_DATASTORE_H_
#define WH_BASE_DB_DATASTORE_H_
#include "Postgres.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * Database connection parameters.
 */
using DBInfo = PGInfo;
/**
 * Database connection health.
 */
using DBHealth = PGHealth;

/**
 * PostgreSQL-based structured data repository
 */
class DataStore: private NonCopyable {
public:
	/**
	 * Constructor: creates an empty repository.
	 */
	DataStore() noexcept;
	/**
	 * Constructor: connects to a database.
	 * @param info connection parameters
	 */
	DataStore(const DBInfo &info);
	/**
	 * Destructor: closes the database.
	 */
	~DataStore();
	/**
	 * Opens a database connection.
	 * @param info connection parameters
	 */
	void open(const DBInfo &info);
	/**
	 * Re-establishes a database connection.
	 * @param blocking true for blocking operation, false otherwise
	 */
	void reset(bool blocking = true);
	/**
	 * Closes the database connection.
	 */
	void close() noexcept;
	/**
	 * Polls database connection's status.
	 * @param timeout wait period in milliseconds. Set to -1 (default) to block
	 * indefinitely, set to zero (0) for non-blocking operation.
	 * @return true if ready to use, false otherwise
	 */
	bool poll(int timeout = -1);
	/**
	 * Probes database connection's health.
	 * @return health code
	 */
	DBHealth health() const noexcept;
	/**
	 * Checks connection parameters and database server's status.
	 * @param info connection parameters
	 * @return true on success, false on error
	 */
	static bool ping(const DBInfo &info) noexcept;
protected:
	/**
	 * Returns the database connection handle.
	 * @return database connection
	 */
	PGconn* connection() const noexcept;
private:
	struct {
		PGPoll poll { PGPoll::CONNECT };
		PGconn *conn { };
	} db;
};

} /* namespace wanhive */

#endif /* WH_BASE_DB_DATASTORE_H_ */
