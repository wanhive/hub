/**
 * @file Monitor.h
 *
 * Monitor Hub
 *
 *
 * Copyright (C) 2026 Wanhive Systems Private Limited (info@wanhive.com)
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

#ifndef WH_EDGE_MONITOR_H_
#define WH_EDGE_MONITOR_H_
#include "../hub/Agent.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Monitor Hub
 * @details This hub monitors the Edge Hubs and supports both end-to-end and
 * group communication.
 */
class Monitor: public Agent {
public:
	/**
	 * Constructor: creates a new monitor hub.
	 * @param uid unique identifier
	 * @param path configuration file's path
	 */
	Monitor(unsigned long long uid, const char *path = nullptr) noexcept;
	/**
	 * Destructor
	 */
	~Monitor();
protected:
	/**
	 * Periodically sends a session request to the designated remote node.
	 * @param interval polling interval
	 * @param sqn request's sequence number
	 * @param tokens default access token count when remote host latency is zero
	 * @return true on success, false on error
	 */
	bool ping(unsigned int interval, unsigned int sqn,
			unsigned int tokens = 0) noexcept;
	/**
	 * Sends a session request to a remote node.
	 * @param id remote node's identifier
	 * @param sqn request's sequence number
	 * @param tokens access token count
	 * @return true on success, false on error
	 */
	bool call(unsigned long long id, unsigned int sqn,
			unsigned int tokens = 0) noexcept;
	/**
	 * Handles the session response from a remote node and updates the
	 * meta-data accordingly.
	 * @param message session response
	 * @return true on success, false on error
	 */
	bool join(const Message *message) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Assigns a remote node for monitoring.
	 * @param id remote node's identifier
	 * @param latency remote node's reporting interval
	 * @return true on success, false on error
	 */
	bool target(unsigned long long id, unsigned int latency = 0) noexcept;
	/**
	 * Returns remote node's identifier.
	 * @return remote node's identifier
	 */
	unsigned long long target() const noexcept;
	/**
	 * Returns remote node's reporting interval.
	 * @return reporting interval
	 */
	unsigned int latency() const noexcept;
	/**
	 * Ends the current session.
	 */
	void end() noexcept;
	//-----------------------------------------------------------------
	void configure(void *arg) override;
	void restore() noexcept override;
	//-----------------------------------------------------------------
private:
	void setup();
	void clear() noexcept;
private:
	struct {
		unsigned long long id;
		unsigned int latency;
		unsigned int sqn;
	} edge;
};

} /* namespace wanhive */

#endif /* WH_EDGE_MONITOR_H_ */
