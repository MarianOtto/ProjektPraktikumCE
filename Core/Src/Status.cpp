/*
 * Status.cpp
 *
 *  Created on: Nov 16, 2023
 *      Author: marian
 */

#include <Status.h>
#include <memory>
#include <queue>
#include "StatusChangedEvent.h"

extern std::unique_ptr<Status> status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;

Status::Status()
:mStatus(StatusType::idle)
{
}

void Status::setResult(double result)
{
	mResult = result;
}

double Status::getResult()
{
	return mResult;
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
