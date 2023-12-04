/*
 * CalculationEvent.cpp
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#include "CalculationEvent.h"
#include "StatusChangedEvent.h"
#include "ShowResultEvent.h"
#include "Status.h"
#include "lcd.h"
#include "LedEvent.h"
#include <memory>
#include <queue>

class ShowResultEvent;

extern std::unique_ptr<Status> status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;

CalculationEvent::CalculationEvent(){};
CalculationEvent::~CalculationEvent(){};

void CalculationEvent::execute(){

	//Measuring:
	HAL_Delay(3000);
	double result = 42;
	//Measurement finished
	event_queue.push(std::make_unique<ShowResultEvent>(result));
}
