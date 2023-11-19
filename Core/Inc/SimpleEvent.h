/*
 * SimpletEvent.h
 *
 *  Created on: Nov 18, 2023
 *      Author: calvin
 */

#ifndef SIMPLEEVENT_H_
#define SIMPLEEVENT_H_

#include "AbstractEvent.h"

class SimpleEvent : public AbstractEvent {
public:
	SimpleEvent();
	virtual ~SimpleEvent();

	virtual void execute();
};

#endif /* SIMPLEEVENT_H_ */