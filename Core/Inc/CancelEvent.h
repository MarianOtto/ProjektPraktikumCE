/*
 * CancelEvent.h
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#ifndef INC_CANCELEVENT_H_
#define INC_CANCELEVENT_H_

#include "AbstractEvent.h"

class CancelEvent : public AbstractEvent
{
public:
	CancelEvent();
	virtual ~CancelEvent();
	void execute() override;
};

#endif /* INC_CANCELEVENT_H_ */
