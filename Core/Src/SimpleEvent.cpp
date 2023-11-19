/*
 * SimpleEvent.cpp
 *
 *  Created on: Nov 18, 2023
 *      Author: adzrin
 */

#include "SimpleEvent.h"
#include <iostream>

SimpleEvent::SimpleEvent() {
	
}

SimpleEvent::~SimpleEvent() {
	
}

void SimpleEvent::execute() {
	std::cout << "Hello World!" << std::endl;
}