/*
 * CalculationEvent.cpp
 *
 *  Created on: Dec 4, 2023
 *      Author: calvin
 */

#include "CalculationEvent.h"
#include "Status.h"
#include "StatusChangedEvent.h"
CalculationEvent::CalculationEvent() {}
CalculationEvent::~CalculationEvent() {}

extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;
extern Status status;
void CalculationEvent::execute() {
	//do the necessary calculations

	status.changeStatus(StatusType::display);
	event_queue.push(std::make_unique<StatusChangedEvent>());
}


