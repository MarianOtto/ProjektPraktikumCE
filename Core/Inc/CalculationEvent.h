/*
 * CalculationEvent.h
 *
 *  Created on: Dec 4, 2023
 *      Author: calvin
 */

#ifndef INC_CALCULATIONEVENT_H_
#define INC_CALCULATIONEVENT_H_

#include "AbstractEvent.h"

class CalculationEvent : public AbstractEvent {
public:
	CalculationEvent();
	virtual ~CalculationEvent();

	void execute() override;
};


#endif /* INC_CALCULATIONEVENT_H_ */
