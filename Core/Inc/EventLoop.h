/*
 * EventLoop.h
 *
 *  Created on: Jan 8, 2024
 *      Author: calvin
 */

#ifndef INC_EVENTLOOP_H_
#define INC_EVENTLOOP_H_

#include <queue>
#include "AbstractEvent.h"
#include <memory>

extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;

void processEvents();


#endif /* INC_EVENTLOOP_H_ */
