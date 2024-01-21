/*
 * StartMeasureEvent.cpp
 *
 *  Created on: Dec 4, 2023
 *      Author: calvin
 */
#include "StartMeasureEvent.h"
#include "StatusChangedEvent.h"
#include "EventLoop.h"
#include "tim.h"
#include "Status.h"
#include "gpio.h"
#include "CalculationEvent.h"

StartMeasureEvent::StartMeasureEvent() {}
StartMeasureEvent::~StartMeasureEvent() {}

extern Status status;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;

extern TIM_HandleTypeDef htim7;

extern volatile int microCount;
extern volatile int Vc_view;

#define Vc_length 10000
extern uint16_t Vc[Vc_length];

void StartMeasureEvent::execute() {
	status.changeStatus(StatusType::processing);

	microCount = 0;
	HAL_TIM_Base_Start_IT(&htim7);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET);

	while (microCount < 10000){
		processEvents();
		if (status.getStatus() == StatusType::abort) {
			break;
		}
	}

	HAL_TIM_Base_Stop_IT(&htim7);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET);

	//uncomment for cube monitor
/*
	for(volatile int i = 0; i < Vc_length; i++){
		Vc_view = Vc[i];
		processEvents();
		HAL_Delay(1);
	}
*/
	if (status.getStatus() == StatusType::processing) {
		event_queue.push(std::make_unique<CalculationEvent>());
	}
	//Enable interrupts/dma for measurement

	//wait with timer for certain amount of time
	//data gets collected into some to be determined data structure

	//end of timer will create calculationEvent to process the data
	//we'll do only that part
}
