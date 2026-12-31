/*
 * DynamicHub.cpp
 *
 * Dynamic hub
 *
 *
 * Copyright (C) 2026 Amit Kumar (amitkriit@gmail.com)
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

#include "DynamicHub.h"
#include "../base/Network.h"
#include "../base/common/Logger.h"

namespace wanhive {

DynamicHub::DynamicHub(unsigned long long uid, const char *path) noexcept :
		Hub { uid, path } {
	clear();
}

DynamicHub::~DynamicHub() {

}

Watcher* DynamicHub::pair(int &sfd, bool blocking, int timeout) {
	Socket *local { };
	int fd { -1 };
	try {
		local = Socket::pair(fd);
		if (blocking) {
			Network::setBlocking(fd, true);
			Network::setTimeout(fd, timeout, timeout);
		}
		attach(local, IO_WR, WATCHER_ACTIVE);
		sfd = fd;
		return local;
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		Network::close(fd);
		delete local;
		throw;
	}
}

bool DynamicHub::reload(int wd, uint32_t mask) noexcept {
	if (wd == -1) { //Overflow
		return false;
	}

	for (unsigned int i = 0; i < TRACKERS; ++i) {
		if (tracker[i].id == wd) {
			tracker[i].events |= mask;
			reload(i);
			return true;
		}
	}

	return false;
}

void DynamicHub::configure(void *arg) {
	try {
		Hub::configure(arg);
		auto reload = getOptions().getBoolean("OPT", "reload");
		WH_LOG_DEBUG("\nRELOAD=%s\n", WH_BOOLF(reload));
		if (reload) {
			setup();
		}
	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	} catch (...) {
		WH_LOG_EXCEPTION_U();
		throw Exception(EX_OPERATION);
	}
}

void DynamicHub::restore() noexcept {
	cleanup();
	Hub::restore();
}

void DynamicHub::onInotification(unsigned long long uid,
		const InotifyEvent *event) noexcept {
	reload(Inotifier::getWatchDescriptor(event), Inotifier::getMask(event));
}

void DynamicHub::reload(unsigned int index) noexcept {
	//REF: https://github.com/guard/guard/wiki/Analysis-of-inotify-events-for-different-editors
	if (tracker[index].events & IN_IGNORED) {
		//Associated file will no longer be monitored
		tracker[index].id = -1;
		tracker[index].events = 0;
	} else if (!(tracker[index].events & IN_CLOSE_WRITE)) { //Write-close
		return;
	} else if (!(tracker[index].events & (IN_MODIFY | IN_ATTRIB))) { //Modification
		//Closed without modification
		tracker[index].events = 0;
		return;
	} else {
		//Reset for next cycle
		tracker[index].events = 0;
	}
	//-----------------------------------------------------------------
	/*
	 * Reload the settings
	 */
	try {
		switch (tracker[index].context) {
		case Profile::CTX_OPTIONS:
			if (tracker[index].id != -1) {
				WH_LOG_INFO(
						"Configuration file has been modified (restart required)");
			} else {
				WH_LOG_WARNING("Configuration file has been ignored");
			}
			break;
		case Profile::CTX_HOSTS_DB:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("Hosts database has been modified");
			} else {
				WH_LOG_WARNING("Hosts database has been ignored");
			}
			break;
		case Profile::CTX_HOSTS_FILE:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("Hosts file has been modified");
				Profile::refresh(Profile::CTX_HOSTS_FILE);
			} else {
				WH_LOG_WARNING("Hosts file has been ignored");
			}
			break;
		case Profile::CTX_KEM_PRIVATE:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("KEM private key file has been modified");
				Profile::refresh(Profile::CTX_KEM_PRIVATE);
			} else {
				WH_LOG_WARNING("KEM private key file has been ignored");
			}
			break;
		case Profile::CTX_KEM_PUBLIC:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("KEM public key file has been modified");
				Profile::refresh(Profile::CTX_KEM_PUBLIC);
			} else {
				WH_LOG_WARNING("KEM public key file has been ignored");
			}
			break;
		case Profile::CTX_DSA_PRIVATE:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("DSA private key file has been modified");
				Profile::refresh(Profile::CTX_DSA_PRIVATE);
			} else {
				WH_LOG_WARNING("DSA private key file has been ignored");
			}
			break;
		case Profile::CTX_DSA_PUBLIC:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("DSA public key file has been modified");
				Profile::refresh(Profile::CTX_DSA_PUBLIC);
			} else {
				WH_LOG_WARNING("DSA public key file has been ignored");
			}
			break;
		case Profile::CTX_SSL_ROOT:
			if (tracker[index].id != -1) {
				WH_LOG_INFO(
						"SSL Root CA certificate has been modified (restart required)");
			} else {
				WH_LOG_WARNING("SSL Root CA certificate has been ignored");
			}
			break;
		case Profile::CTX_SSL_CERT:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("SSL certificate has been modified");
				Profile::refresh(Profile::CTX_SSL_CERT);
			} else {
				WH_LOG_WARNING("SSL certificate has been ignored");
			}
			break;
		case Profile::CTX_SSL_PRIVATE:
			if (tracker[index].id != -1) {
				WH_LOG_INFO("SSL private key has been modified");
				Profile::refresh(Profile::CTX_SSL_PRIVATE);
			} else {
				WH_LOG_WARNING("SSL private key has been ignored");
			}
			break;
		default:
			WH_LOG_ERROR("Martian attack!");
			break;
		}
	} catch (const BaseException &e) {
		//Hub has been damaged, report problem and exit
		WH_LOG_EXCEPTION(e);
		exit(EXIT_FAILURE);
	}
}

void DynamicHub::setup() {
	cleanup(); //Just in case
	try {
		//Events we are interested in: modify-> close
		const uint32_t events = IN_MODIFY | IN_ATTRIB | IN_CLOSE_WRITE;
		if (auto path = getPath(Profile::CTX_OPTIONS); path) {
			tracker[0].id = track(path, events);
			tracker[0].context = Profile::CTX_OPTIONS;
		}

		if (auto path = getPath(Profile::CTX_HOSTS_DB); path) {
			tracker[1].id = track(path, events);
			tracker[1].context = Profile::CTX_HOSTS_DB;
		}

		if (auto path = getPath(Profile::CTX_HOSTS_FILE); path) {
			tracker[2].id = track(path, events);
			tracker[2].context = Profile::CTX_HOSTS_FILE;
		}

		if (auto path = getPath(Profile::CTX_KEM_PRIVATE); path) {
			tracker[3].id = track(path, events);
			tracker[3].context = Profile::CTX_KEM_PRIVATE;
		}

		if (auto path = getPath(Profile::CTX_KEM_PUBLIC); path) {
			tracker[4].id = track(path, events);
			tracker[4].context = Profile::CTX_KEM_PUBLIC;
		}

		if (auto path = getPath(Profile::CTX_DSA_PRIVATE); path) {
			tracker[5].id = track(path, events);
			tracker[5].context = Profile::CTX_DSA_PRIVATE;
		}

		if (auto path = getPath(Profile::CTX_DSA_PUBLIC); path) {
			tracker[6].id = track(path, events);
			tracker[6].context = Profile::CTX_DSA_PUBLIC;
		}

		if (auto path = getPath(Profile::CTX_SSL_ROOT); path) {
			tracker[7].id = track(path, events);
			tracker[7].context = Profile::CTX_SSL_ROOT;
		}

		if (auto path = getPath(Profile::CTX_SSL_CERT); path) {
			tracker[8].id = track(path, events);
			tracker[8].context = Profile::CTX_SSL_CERT;
		}

		if (auto path = getPath(Profile::CTX_SSL_PRIVATE); path) {
			tracker[9].id = track(path, events);
			tracker[9].context = Profile::CTX_SSL_PRIVATE;
		}

	} catch (const BaseException &e) {
		WH_LOG_EXCEPTION(e);
		throw;
	}
}

void DynamicHub::cleanup() noexcept {
	for (unsigned int i = 0; i < TRACKERS; ++i) {
		if (tracker[i].id != -1) {
			Hub::untrack(tracker[i].id);
		}
		tracker[i] = { -1, -1, 0 };
	}
}

void DynamicHub::clear() noexcept {
	for (unsigned int i = 0; i < TRACKERS; ++i) {
		tracker[i] = { -1, -1, 0 };
	}
}

} /* namespace wanhive */
