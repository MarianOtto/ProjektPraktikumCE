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
#include <stm32f4xx_hal.h>

class StatusChanged;
extern Status status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;

CancelEvent::CancelEvent(){};
CancelEvent::~CancelEvent(){};
extern int wait_count;
void CancelEvent::execute()
{
	//Disable button interrupts
	status.changeStatus(StatusType::abort);
	event_queue.push(std::make_unique<StatusChangedEvent>());

	while (!event_queue.empty()) {
		  std::unique_ptr<AbstractEvent> event = std::move(event_queue.front());

		  event_queue.pop();

		  event->execute();
	}

	//Stop Measurement
	//Clean up
	wait_count = 0;
	HAL_Delay(2000); //Simulate clean up and stop
	status.changeStatus(StatusType::idle);
	event_queue.push(std::make_unique<StatusChangedEvent>());
	//Enable button interrupts
}



