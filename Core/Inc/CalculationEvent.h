/*
 * CalculationEvent.h
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#ifndef INC_CALCULATIONEVENT_H_
#define INC_CALCULATIONEVENT_H_

#include "AbstractEvent.h"

class CalculationEvent : public AbstractEvent{
public:
	CalculationEvent();
	virtual ~CalculationEvent();
	void execute() override;
};

#endif



