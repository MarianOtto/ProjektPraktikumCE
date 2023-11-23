/*
 * LedEvent.cpp
 *
 *  Created on: Nov 23, 2023
 *      Author: calvin
 */

#include <LedEvent.h>
#include <stm32f4xx_hal.h>
namespace LedEvent {

Green::Green() {}
Green::~Green() {}
void Green::execute() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0,GPIO_PIN_SET);
}

GreenBlinking::GreenBlinking() {}
GreenBlinking::~GreenBlinking() {}
void GreenBlinking::execute() {
	return; //We'll see
}

Red::Red() {}
Red::~Red() {}
void Red::execute() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7,GPIO_PIN_SET);
}

Blue::Blue() {}
Blue::~Blue() {}
void Blue::execute() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_SET);
}

Reset::Reset() {}
Reset::~Reset() {}
void Reset::execute() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_RESET);
}

};
