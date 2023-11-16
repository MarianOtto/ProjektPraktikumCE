/*
 * AbstractEvent.h
 *
 *  Created on: Nov 16, 2023
 *      Author: calvin
 */

#ifndef ABSTRACTEVENT_H_
#define ABSTRACTEVENT_H_

class AbstractEvent {
public:
	AbstractEvent();
	virtual ~AbstractEvent();

	//I just need that to build the Eventloop correctly
	//The class needs to be abstract so errors are correct
	virtual void execute() = 0;
};

#endif /* ABSTRACTEVENT_H_ */
