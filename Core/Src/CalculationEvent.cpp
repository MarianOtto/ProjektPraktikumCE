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

CalculationEvent::CalculationEvent() {}
CalculationEvent::~CalculationEvent() {}

extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;
extern Status status;
extern uint16_t Vc[];



void CalculationEvent::execute() {
	//do the necessary calculations
	float tau = AdvancedTauFinder::determine_tau(LazyFloatCastAndScale(Vc), LazyGenerateTime(0.00005), 10000);
	status.setTau(tau);
	if (status.getStatus() == StatusType::processing) {
		status.changeStatus(StatusType::display);
	}
}


