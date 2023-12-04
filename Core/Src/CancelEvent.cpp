/*
 * CancelEvent.cpp
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#include "CancelEvent.h"
#include "StatusChangedEvent.h"
#include "Status.h"
#include <memory>
#include <queue>

extern std::unique_ptr<Status> status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;
extern bool finishedCleaning;

CancelEvent::CancelEvent(){};
CancelEvent::~CancelEvent(){};

void CancelEvent::execute()
{
	//Stop Measurement
	while(!event_queue.empty()){
		event_queue.pop();
	}
	status->changeStatus(StatusType::abort);
	finishedCleaning = 1; //Should be set in the Cleaning Event
}



