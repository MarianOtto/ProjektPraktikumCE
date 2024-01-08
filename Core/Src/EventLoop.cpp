/*
 * EventLoop.cpp
 *
 *  Created on: Jan 8, 2024
 *      Author: calvin
 */


#include "EventLoop.h"

void processEvents() {
	while (!event_queue.empty()) {
		  std::unique_ptr<AbstractEvent> event = std::move(event_queue.front());

		  event_queue.pop();

		  event->execute();
	}
}
