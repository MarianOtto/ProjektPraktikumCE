/*
 * ShowResultEvent.h
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#ifndef INC_SHOWRESULTEVENT_H_
#define INC_SHOWRESULTEVENT_H_

#include "AbstractEvent.h"

class ShowResultEvent : public AbstractEvent{
private:
	double mResult;
public:
	ShowResultEvent();
	ShowResultEvent(double result);
	virtual ~ShowResultEvent();
	void execute(void) override;
};



#endif /* INC_SHOWRESULTEVENT_H_ */
