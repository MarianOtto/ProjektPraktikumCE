/*
 * AbstractEvent.h
 *
 *  Created on: Nov 16, 2023
 *      Author: calvin
 */

#ifndef ABSTRACTEVENT_H_
#define ABSTRACTEVENT_H_

#include <queue>
#include <memory>

#ifdef __cplusplus
extern "C"
{
#endif

class AbstractEvent {
public:
	AbstractEvent();
	virtual ~AbstractEvent();

	//I just need that to build the Eventloop correctly
	//The class needs to be abstract so errors are correct
	virtual void execute() = 0;
};

#ifdef __cplusplus
}
#endif

#endif /* ABSTRACTEVENT_H_ */
