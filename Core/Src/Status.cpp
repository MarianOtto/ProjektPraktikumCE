/*
 * Status.cpp
 *
 *  Created on: Nov 16, 2023
 *      Author: marian
 */

#include <Status.h>
#include "StatusChangedEvent.h"
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;


Status::Status()
:mStatus(StatusType::idle)
{
}

void Status::changeStatus(StatusType type)
{
	mStatus = type;
	event_queue.push(std::make_unique<StatusChangedEvent>());
}

StatusType Status::getStatus()
{
	return mStatus;
}

void Status::setTau(float tau) {this->tau = tau;}
float Status::getTau() {return tau;}
