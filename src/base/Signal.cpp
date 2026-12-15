/*
 * Signal.cpp
 *
 * Common signal handling routines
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

#include "Signal.h"
#include "unix/SignalAction.h"
#include "unix/TSignal.h"

namespace wanhive {

void Signal::block() {
	SignalSet ss(true);
	TSignal::setMask(SIG_SETMASK, ss);
}

void Signal::unblock() {
	SignalSet ss(false);
	TSignal::setMask(SIG_SETMASK, ss);
}

void Signal::block(int signum) {
	SignalSet ss(false);
	ss.add(signum);
	TSignal::setMask(SIG_BLOCK, ss);
}

void Signal::unblock(int signum) {
	SignalSet ss(false);
	ss.add(signum);
	TSignal::setMask(SIG_UNBLOCK, ss);
}

void Signal::ignore(int signum) {
	SignalAction sa(true);
	sa.setHandler(SIG_IGN);
	sa.install(signum);
}

void Signal::reset(int signum) {
	SignalAction sa(false);
	sa.install(signum);
}

void Signal::handle(int signum, void (*handler)(int), bool restart) {
	if (!handler) {
		handler = SignalAction::dummy;
	}

	SignalAction sa(restart);
	sa.setHandler(handler);
	sa.install(signum);
}

} /* namespace wanhive */
