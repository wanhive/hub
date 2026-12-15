/**
 * @file Job.h
 *
 * Asynchronous task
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

#ifndef WH_HUB_JOB_H_
#define WH_HUB_JOB_H_
#include "../base/common/Activity.h"
#include "../base/Thread.h"

/*! @namespace wanhive */
namespace wanhive {
/**
 * @brief Asynchronous Task
 * @details Simplifies thread management and task execution.
 */
class Job: private Activity {
public:
	/**
	 * Constructor: creates a new job.
	 */
	Job() noexcept;
	/**
	 * Destructor: aborts if the job was not stopped.
	 */
	~Job();
protected:
	/**
	 * Starts the job in a separate thread.
	 * @param arg additional argument
	 * @return true on success, false if no action is available
	 */
	bool start(void *arg);
	/**
	 * Stops the job.
	 */
	void stop();
private:
	/*
	 * Activity interface adapters
	 */
	bool doable() const noexcept override;
	void act(void *arg) noexcept override;
	void cease() noexcept override;
private:
	class Runner: public Task {
	public:
		Runner(Activity &action) noexcept;
		~Runner();
		void run(void *arg) noexcept override;
		int getStatus() const noexcept override;
		void setStatus(int status) noexcept override;
	private:
		Activity &action;
	};
private:
	Runner runner;
	Thread *thread { };
};

} /* namespace wanhive */

#endif /* WH_HUB_JOB_H_ */
