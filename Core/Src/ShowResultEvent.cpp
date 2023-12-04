/*
 * ShowResultEvent.cpp
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#include "ShowResultEvent.h"
#include "StatusChangedEvent.h"
#include "Status.h"
#include "lcd.h"
#include "LedEvent.h"
#include <memory>
#include <queue>

extern std::unique_ptr<Status> status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;

ShowResultEvent::ShowResultEvent(){};
ShowResultEvent::ShowResultEvent(double result){mResult = result;};
ShowResultEvent::~ShowResultEvent(){};

void ShowResultEvent::execute(void){
	status->setResult(mResult);
	status->changeStatus(StatusType::display);
}
