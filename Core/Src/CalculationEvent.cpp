/*
 * CalculationEvent.cpp
 *
 *  Created on: Dec 4, 2023
 *      Author: calvin
 */

#include "CalculationEvent.h"
#include "Status.h"
#include "StatusChangedEvent.h"
#include "FindTau.h"
#include "ArrayDatastructures.h"
#include "stm32f4xx_hal.h"
#include "usart.h"
#include <string.h>
#include <stdio.h>
CalculationEvent::CalculationEvent() {}
CalculationEvent::~CalculationEvent() {}

extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;
extern Status status;
extern uint16_t Vc[];



void CalculationEvent::execute() {
	//do the necessary calculations
	float tau = AdvancedTauFinder::determine_tau(LazyFloatCastAndScale(Vc), LazyGenerateTime(0.0001), 10000);
	status.setTau(tau);
	char msg[20];
	  sprintf(msg, "%f\r\n", tau);
	  HAL_UART_Transmit(&huart3, (const uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
	status.changeStatus(StatusType::display);
}


