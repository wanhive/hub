/**
 * @file Socket.h
 *
 * Message stream watcher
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

#ifndef WH_HUB_SOCKET_H_
#define WH_HUB_SOCKET_H_
#include "../base/common/Source.h"
#include "../base/ds/Pooled.h"
#include "../base/ds/StaticBuffer.h"
#include "../base/ds/StaticCircularBuffer.h"
#include "../base/ipc/inet.h"
#include "../base/security/SSLContext.h"
#include "../reactor/Watcher.h"
#include "../util/Message.h"
#include "Topic.h"

/*! @namespace wanhive */
namespace wanhive {
//-----------------------------------------------------------------
/**
 * Enumeration of socket flags, should not conflict with the watcher flags
 */
enum SocketFlag : uint32_t {
	SOCKET_PRIORITY = 1024, /**< Priority connection */
	SOCKET_OVERLAY = 2048, /**< Overlay connection */
	SOCKET_LOCAL = 4096 /**< Unix domain socket connection */
};

/**
 * Enumeration of socket types
 */
enum SocketType {
	SOCKET_LISTENER = 1, /**< Listening socket */
	SOCKET_PROXY = 2 /**< Outgoing connection socket  */
};
//-----------------------------------------------------------------
/**
 * @brief Message Stream Watcher
 * @details Supports two-way Message exchange over TCP/IP.
 * @note Not thread safe
 */
class Socket final: public Pooled<Socket>,
		public Source<unsigned char>,
		public Watcher {
public:
	/**
	 * Constructor: assigns a file descriptor.
	 * @param fd file descriptor
	 */
	Socket(int fd) noexcept;
	/**
	 * Constructor: assigns a secure connection object.
	 * @param ssl SSL/TLS connection object
	 */
	Socket(SSL *ssl);
	/**
	 * Constructor: connects to a host.
	 * @param ni host's address, set the service field to "unix" for unix domain
	 * socket connection.
	 * @param blocking true for blocking IO, false for non-blocking IO (default)
	 * @param timeout blocking IO timeout value in milliseconds, 0 to block
	 * forever, -1 to ignore (default).
	 */
	Socket(const NameInfo &ni, bool blocking = false, int timeout = -1);
	/**
	 * Constructor: creates a host which can accept incoming connections.
	 * @param service service's name (usually a port number for TCP/IP socket,
	 * or a pathname for unix domain socket).
	 * @param backlog listening backlog
	 * @param isUnix true for unix domain socket, false for TCP/IP
	 * @param blocking true for blocking IO, false for non-blocking IO (default)
	 */
	Socket(const char *service, unsigned int backlog, bool isUnix = false,
			bool blocking = false);
	/**
	 * Destructor
	 */
	~Socket();
	//-----------------------------------------------------------------
	/*
	 * Custom allocator and deallocator
	 */
	void* operator new(size_t size);
	void operator delete(void *p);
	//-----------------------------------------------------------------
	/*
	 * Source interface implementation
	 */
	size_t emit(unsigned char *dest, size_t count) noexcept override;
	bool emit(unsigned char &dest) noexcept override;
	size_t available() const noexcept override;
	bool drain() noexcept override;
	//-----------------------------------------------------------------
	/*
	 * Watcher interface implementation
	 */
	void start() override;
	void stop() noexcept override;
	bool callback(void *arg) noexcept override;
	bool publish(void *arg) noexcept override;
	void setTopic(unsigned int index) noexcept override;
	void clearTopic(unsigned int index) noexcept override;
	bool testTopic(unsigned int index) const noexcept override;
	unsigned long long getOption(int name) const noexcept override;
	void setOption(int name, unsigned long long value) noexcept override;
	//-----------------------------------------------------------------
	/**
	 * Accepts an incoming connection request.
	 * @param blocking true to set blocking IO mode for the new connection,
	 * false for non-blocking IO.
	 * @return newly accepted connection, nullptr if the call would block
	 */
	Socket* accept(bool blocking = false);
	/**
	 * Reads incoming messages (see Socket::getMessage()).
	 * @return the number of bytes read on success (possible zero(0) if the
	 * internal buffer is full), zero(0) if the connection is non-blocking and
	 * the read operation would block, -1 if the connection was closed cleanly.
	 */
	ssize_t read();
	/**
	 * Writes outgoing messages to the managed connection.
	 * @return the number of bytes written, possibly zero (0) if the outgoing
	 * messages queue is empty.
	 */
	ssize_t write();
	//-----------------------------------------------------------------
	/**
	 * Obtains the next incoming message.
	 * @return incoming message, nullptr if not available
	 */
	Message* message();
	/**
	 * Returns the number of received messages.
	 * @return received messages count
	 */
	unsigned long long received() const noexcept;
	/**
	 * Returns the number of sent messages.
	 * @return sent messages count
	 */
	unsigned long long sent() const noexcept;
	//-----------------------------------------------------------------
	/**
	 * Provides direct access to the staging buffer.
	 * @return staging buffer's reference
	 */
	auto& staging() noexcept {
		return dump.staging;
	}
	/**
	 * Provides direct read-only access to the staging buffer.
	 * @return staging buffer's reference
	 */
	const auto& staging() const noexcept {
		return dump.staging;
	}
	/**
	 * Provides mutable access to the usage-agnostic scratch buffer.
	 * @return base pointer and byte capacity
	 */
	Cache scratch() noexcept {
		return {dump.scratch, sizeof(dump.scratch)};
	}
	/**
	 * Provides read-only access to the usage-agnostic scratch buffer.
	 * @return const base pointer and byte capacity
	 */
	Data scratch() const noexcept {
		return {dump.scratch, sizeof(dump.scratch)};
	}
	//-----------------------------------------------------------------
	/**
	 * Creates an unnamed socket pair.
	 * @param sfd stores the paired file descriptor
	 * @param blocking true for blocking IO, false for non-blocking IO
	 * @return paired connection
	 */
	static Socket* pair(int &sfd, bool blocking = false);
	/**
	 * Sets secure connections' context.
	 * @param ctx SSL/TLS context
	 */
	static void setSSLContext(SSLContext *ctx) noexcept;
private:
	ssize_t socketRead();
	ssize_t socketWrite();
	ssize_t secureRead();
	ssize_t sslRead(void *buf, size_t count);
	ssize_t secureWrite();
	ssize_t sslWrite(const void *buf, size_t count);
	bool handshake();
	void updateOutFlag() noexcept;
	unsigned int post() noexcept;
	void offload(size_t bytes) noexcept;
	void cleanup() noexcept;
public:
	/*! Minimum value for active socket identifier */
	static constexpr uint64_t MIN_ACTIVE_ID = 0;
	/*! Maximum value for active socket identifier */
	static constexpr uint64_t MAX_ACTIVE_ID = INT64_MAX;
	/*! Incoming message buffer's size in bytes (must be power of two) */
	static constexpr unsigned int READ_BUFFER_SIZE = (Message::MTU << 3);
	/*! Outgoing message queue's size (must be power of two) */
	static constexpr unsigned int OUT_QUEUE_SIZE = 1024;
	/*! Staging buffer's size in bytes */
	static constexpr unsigned int STAGING_SIZE = 4096;
	/*! Usage-agnostic storage size in bytes */
	static constexpr unsigned int SCRATCH_SIZE = 128;
private:
	Topic subscriptions;
	//-----------------------------------------------------------------
	struct {
		SSL *ssl { };
		bool callRead { };
		bool callWrite { };
		bool verified { };
	} secure;
	//-----------------------------------------------------------------
	struct {
		unsigned long long in { };
		unsigned long long out { };
	} traffic;

	unsigned int backlog { };
	Message *next { };
	StaticCircularBuffer<unsigned char, READ_BUFFER_SIZE> in;
	StaticCircularBuffer<Message*, OUT_QUEUE_SIZE> out;
	StaticBuffer<iovec, OUT_QUEUE_SIZE> egress;
	//-----------------------------------------------------------------
	struct {
		StaticBuffer<unsigned char, STAGING_SIZE> staging; //
		alignas(max_align_t) unsigned char scratch[SCRATCH_SIZE] { };
	} dump;
	//-----------------------------------------------------------------
	static SSLContext *sslCtx;
};

} /* namespace wanhive */

#endif /* WH_HUB_SOCKET_H_ */
