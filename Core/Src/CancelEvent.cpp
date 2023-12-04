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
#include <stm32f4xx_hal.h>

extern std::unique_ptr<Status> status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;
extern bool finishedCleaning;

CancelEvent::CancelEvent(){};
CancelEvent::~CancelEvent(){};
extern int wait_count;
void CancelEvent::execute()
{
	//Disable button interrupts
	status.changeStatus(StatusType::abort);

	while (!event_queue.empty()) {
		  event_queue.pop();
	}

	//Stop Measurement
	//Clean up
	wait_count = 0;
	HAL_Delay(5000); //Simulate clean up and stop
	status.changeStatus(StatusType::idle);
	//Enable button interrupts
}



