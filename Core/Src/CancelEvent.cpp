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
#include "EventLoop.h"
class StatusChanged;
extern Status status;

CancelEvent::CancelEvent(){};
CancelEvent::~CancelEvent(){};
extern int wait_count;
void CancelEvent::execute()
{
	//Disable button interrupts
	status.changeStatus(StatusType::abort);

	processEvents();

	//Stop Measurement
	//Clean up
	wait_count = 0;
	//HAL_Delay(5000); //Simulate clean up and stop
	status.changeStatus(StatusType::idle);
	//Enable button interrupts
}



