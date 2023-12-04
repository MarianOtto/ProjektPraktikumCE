/*
 * StartMeasureEvent.h
 *
 *  Created on: Dec 4, 2023
 *      Author: calvin
 */

#ifndef INC_STARTMEASUREEVENT_H_
#define INC_STARTMEASUREEVENT_H_

#include "AbstractEvent.h"


class StartMeasureEvent : public AbstractEvent {
public:
	StartMeasureEvent();
	virtual ~StartMeasureEvent();

	void execute() override;
};



#endif /* INC_STARTMEASUREEVENT_H_ */
