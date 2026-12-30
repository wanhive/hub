/**
 * @file wanhive-base.h
 *
 * Base headers
 *
 *
 * Copyright (C) 2020 Wanhive Systems Private Limited (info@wanhive.com)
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

#ifndef WANHIVE_BASE_H_
#define WANHIVE_BASE_H_

/*
 * Common
 */
#include "base/common/Activity.h"
#include "base/common/CommandLine.h"
#include "base/common/Duplex.h"
#include "base/common/Logger.h"

/*
 * Databases
 */
#include "base/db/DataStore.h"
#include "base/db/SQLite.h"

/*
 * Data structures
 */
#include "base/ds/BinaryHeap.h"
#include "base/ds/Buffer.h"
#include "base/ds/CircularBuffer.h"
#include "base/ds/Encoding.h"
#include "base/ds/Feature.h"
#include "base/ds/Gradient.h"
#include "base/ds/Handle.h"
#include "base/ds/Mean.h"
#include "base/ds/Khash.h"
#include "base/ds/MersenneTwister.h"
#include "base/ds/Pooled.h"
#include "base/ds/ReadyList.h"
#include "base/ds/Scratch.h"
#include "base/ds/Serializer.h"
#include "base/ds/State.h"
#include "base/ds/StaticBuffer.h"
#include "base/ds/StaticCircularBuffer.h"
#include "base/ds/Tokens.h"
#include "base/ds/UID.h"

/*
 * IPC library
 */
#include "base/ipc/DNS.h"
#include "base/ipc/NetworkAddressException.h"

/*
 * System utilities
 */
#include "base/Network.h"
#include "base/Options.h"
#include "base/Selector.h"
#include "base/Signal.h"
#include "base/Storage.h"
#include "base/System.h"
#include "base/Thread.h"
#include "base/Timer.h"
#include "base/TurnGate.h"
#include "base/Wiper.h"

/*
 * Cryptography
 */
#include "base/security/CryptoUtils.h"
#include "base/security/CSPRNG.h"
#include "base/security/Ed25519.h"
#include "base/security/MLDsa.h"
#include "base/security/MLKem.h"
#include "base/security/Rsa.h"
#include "base/security/Sha.h"
#include "base/security/Srp.h"
#include "base/security/SSLContext.h"
#include "base/security/Trust.h"
#include "base/security/X25519.h"

/*
 * System library
 */
#include "base/unix/Config.h"
#include "base/unix/Directory.h"
#include "base/unix/Environment.h"
#include "base/unix/Fcntl.h"
#include "base/unix/File.h"
#include "base/unix/FileStream.h"
#include "base/unix/FileSystem.h"
#include "base/unix/FStat.h"
#include "base/unix/Group.h"
#include "base/unix/Mounts.h"
#include "base/unix/OS.h"
#include "base/unix/PGroup.h"
#include "base/unix/Process.h"
#include "base/unix/PSession.h"
#include "base/unix/PSignal.h"
#include "base/unix/SignalAction.h"
#include "base/unix/SignalSet.h"
#include "base/unix/SystemException.h"
#include "base/unix/Time.h"
#include "base/unix/TSignal.h"
#include "base/unix/User.h"
#include "base/unix/WorkingDirectory.h"

#endif /* WANHIVE_BASE_H_ */
