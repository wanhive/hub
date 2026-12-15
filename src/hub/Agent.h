/**
 * @file Agent.h
 *
 * Wanhive Agent
 *
 *
 * Copyright (C) 2019 Amit Kumar (amitkriit@gmail.com)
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

#ifndef WH_HUB_AGENT_H_
#define WH_HUB_AGENT_H_
#include "DynamicHub.h"
#include "../util/Verifier.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Wanhive Agent
 * @details Base class for client applications.
 */
class Agent: public DynamicHub {
public:
	/**
	 * Constructor: creates a new agent.
	 * @param uid unique identifier
	 * @param path configuration file's path
	 */
	Agent(unsigned long long uid, const char *path = nullptr) noexcept;
	/**
	 * Destructor
	 */
	~Agent();
protected:
	//-----------------------------------------------------------------
	void expel(Watcher *w) noexcept override;
	void configure(void *arg) override;
	void restore() noexcept override;
	void maintain() noexcept override;
	void route(Message *message) noexcept override;
	//-----------------------------------------------------------------
	/**
	 * Checks the network connection.
	 * @return true if connected, false otherwise
	 */
	bool connected() const noexcept;
	/**
	 * Sets a secure password for authentication.
	 * @param password the secure password
	 * @param length password length in bytes
	 * @param rounds password hash rounds
	 */
	void setPassword(const unsigned char *password, unsigned int length,
			unsigned int rounds) noexcept;
	//-----------------------------------------------------------------
	/**
	 * Gets the default periodic timer's recurring interval.
	 * @return interval duration in milliseconds
	 */
	unsigned int cycle() const noexcept;
	/**
	 * Provides a time-stamp suitable for recording when an event occurs.
	 * @return seconds elapsed since the Epoch
	 */
	double timestamp() const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Requests subscription to the specified topic.
	 * @param topic the topic identifier
	 * @return true on success, false on error
	 */
	bool subscribe(unsigned int topic) noexcept;
	/**
	 * Cancels the subscription to the specified topic.
	 * @param topic the topic identifier
	 * @return true on success, false on error
	 */
	bool unsubscribe(unsigned int topic) noexcept;
	/**
	 * Handles a subscription response.
	 * @param message subscription response
	 * @param topic stores the topic identifier
	 * @return true on success, false on error
	 */
	bool subscribe(const Message *message, unsigned int &topic) const noexcept;
	/**
	 * Handles a subscription cancellation response.
	 * @param message cancellation response
	 * @param topic stores the topic identifier
	 * @return true on success, false on error
	 */
	bool unsubscribe(const Message *message, unsigned int &topic) const noexcept;
	//-----------------------------------------------------------------
private:
	void connectToAuthenticator() noexcept;
	void connectToOverlay() noexcept;
	void initAuthentication() noexcept;
	void findRoot() noexcept;
	void initAuthorization() noexcept;
	Message* createIdentificationRequest();
	void processIdentificationResponse(const Message *msg) noexcept;
	Message* createAuthenticationRequest();
	void processAuthenticationResponse(const Message *msg) noexcept;
	Message* createFindRootRequest();
	void processFindRootResponse(const Message *msg) noexcept;
	Message* createTokenRequest(bool verify);
	void processTokenResponse(const Message *msg) noexcept;
	Message* createRegistrationRequest(bool sign);
	void processRegistrationResponse(Message *msg) noexcept;
	//-----------------------------------------------------------------
	void setStage(int stage) noexcept;
	int getStage() const noexcept;
	bool isStage(int stage) const noexcept;
	bool isExternalAuthEnabled() const noexcept;
	void loadIdentifiers(bool auth);
	void clearIdentifiers() noexcept;
	void clear() noexcept;
private:
	struct {
		bool passkey;
		unsigned char password[64];
		unsigned int passwordLength;
		unsigned int rounds;
		unsigned int timeout;
		unsigned int pause;
	} ctx;
	//-----------------------------------------------------------------
	struct {
		StaticBuffer<unsigned long long, 16> ids;
		unsigned long long root;

		Socket *auth;
		Socket *node;

		Hash hf;
		Digest nonce;
		Verifier verifier;

		Timer timer;
		unsigned int count;
		int stage;
		bool connected;
	} boot;
};

} /* namespace wanhive */

#endif /* WH_HUB_AGENT_H_ */
