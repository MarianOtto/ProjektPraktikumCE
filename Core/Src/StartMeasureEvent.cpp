/*
 * StartMeasureEvent.cpp
 *
 *  Created on: Dec 4, 2023
 *      Author: calvin
 */
#include "StartMeasureEvent.h"
#include "StatusChangedEvent.h"
#include "Status.h"
StartMeasureEvent::StartMeasureEvent() {}
StartMeasureEvent::~StartMeasureEvent() {}

extern Status status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;
void StartMeasureEvent::execute() {
	status.changeStatus(StatusType::processing);
	event_queue.push(std::make_unique<StatusChangedEvent>());

	//Enable interrupts/dma for measurement

	//wait with timer for certain amount of time
	//data gets collected into some to be determined data structure

	//end of timer will create calculationEvent to process the data
	//we'll do only that part
}
