/*
 * StatusChangedEvent.h
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#ifndef INC_STATUSCHANGEDEVENT_H_
#define INC_STATUSCHANGEDEVENT_H_
#include "AbstractEvent.h"

class StatusChangedEvent: public AbstractEvent
{
public:
	StatusChangedEvent();
	virtual ~StatusChangedEvent();
	void execute();
};



#endif /* INC_STATUSCHANGEDEVENT_H_ */
