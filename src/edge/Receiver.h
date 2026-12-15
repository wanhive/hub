/**
 * @file Receiver.h
 *
 * Receiver Hub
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

#ifndef WH_EDGE_RECEIVER_H_
#define WH_EDGE_RECEIVER_H_
#include "Monitor.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Receiver Hub
 * @details This hub accepts incoming messages for both end-to-end and
 * group communication.
 */
class Receiver: public Monitor {
public:
	/**
	 * Constructor: creates a new receiver hub.
	 * @param uid unique identifier
	 * @param path configuration file's path
	 */
	Receiver(unsigned long long uid, const char *path = nullptr) noexcept;
	/**
	 * Destructor
	 */
	~Receiver();
protected:
	/**
	 * Gets the topic identifier.
	 * @return topic identifier
	 */
	unsigned int channel() const noexcept;
	/**
	 * Gets the subscription status.
	 * @return true if subscribed, false otherwise
	 */
	bool subscribed() const noexcept;
	/**
	 * Gets the multicast option flag.
	 * @return true if enabled, false if disabled
	 */
	bool multicast() const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Initiates a subscription request.
	 * @return true on success, false on error
	 */
	bool subscribe() noexcept;
	/**
	 * Initiates a subscription cancellation request.
	 * @return true on success, false on error
	 */
	bool unsubscribe() noexcept;
	/**
	 * Processes a subscription response.
	 * @param message the response
	 * @return true on success, false on error
	 */
	bool subscribe(const Message *message) noexcept;
	/**
	 * Processes a subscription cancellation response.
	 * @param message the response
	 * @return true on success, false on error
	 */
	bool unsubscribe(const Message *message) noexcept;
	//-----------------------------------------------------------------
	void expel(Watcher *w) noexcept override;
	void configure(void *arg) override;
	void restore() noexcept override;
	void maintain() noexcept override;
	void route(Message *message) noexcept override;
	//-----------------------------------------------------------------
private:
	//-----------------------------------------------------------------
	void onAlarm(unsigned long long uid, unsigned long long ticks) noexcept
			override;
	//-----------------------------------------------------------------
	/**
	 * Adapter: processes the incoming messages.
	 * @param message incoming message
	 * @return true on success, false on error
	 */
	virtual bool answer(Message *message) noexcept;
	/**
	 * Adapter: processes the session response.
	 * @param message session response
	 * @return true on success, false on error
	 */
	virtual bool onboard(Message *message) noexcept;
	//-----------------------------------------------------------------
	bool receive(Message *message) noexcept;
	void subscribed(bool status) noexcept;
	void setup();
	void clear() noexcept;
private:
	Timer timer;
	struct {
		unsigned int channel;
		unsigned int sqn;
		bool subscribed;
		bool multicast;
	} ctx;
};

} /* namespace wanhive */

#endif /* WH_EDGE_RECEIVER_H_ */
