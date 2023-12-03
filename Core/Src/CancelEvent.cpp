/*
 * CancelEvent.cpp
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#include "CancelEvent.h"
#include "StatusChangedEvent.h"
#include "LedEvent.h"
#include "Status.h"
#include <memory>
#include <queue>

class StatusChanged;
extern Status status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;

CancelEvent::CancelEvent(){};
CancelEvent::~CancelEvent(){};

void CancelEvent::execute()
{
	//Stop Measurement
	status.changeStatus(StatusType::abort);
	event_queue.push(std::make_unique<LedEvent::Red>());
	event_queue.push(std::make_unique<StatusChangedEvent>());
}



