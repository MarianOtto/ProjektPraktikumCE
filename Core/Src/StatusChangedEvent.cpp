/*
 * StatusChangedEvent.cpp
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#include "StatusChangedEvent.h"
#include "Status.h"
#include "lcd.h"
#include "LedEvent.h"

extern Status status;
extern LCD_HandleTypeDef hlcd;
extern std::queue<std::unique_ptr<AbstractEvent>> event_queue;
void StatusOutput(LCD_HandleTypeDef *dev, Status status);

StatusChangedEvent::StatusChangedEvent(){};
StatusChangedEvent::~StatusChangedEvent(){};

void StatusChangedEvent::execute()
{
	StatusOutput(&hlcd, status);
}


void StatusOutput(LCD_HandleTypeDef *dev, Status status)
{
	StatusType statusValue = status.getStatus();
	switch(statusValue){
		case StatusType::idle:
			event_queue.push(std::make_unique<LedEvent::Reset>());
			event_queue.push(std::make_unique<LedEvent::Green>());
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Idle...");
			LCD_SetCursor(dev, 1, 0);
			LCD_Print(dev,"Button to start");
			break;
		case StatusType::processing:
			event_queue.push(std::make_unique<LedEvent::Reset>());
			event_queue.push(std::make_unique<LedEvent::GreenBlinking>());
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Processing...");
			LCD_SetCursor(dev, 1, 0);
			LCD_Print(dev,"Button to stop");
			break;
		case StatusType::display:
			event_queue.push(std::make_unique<LedEvent::Reset>());
			event_queue.push(std::make_unique<LedEvent::Blue>());
			/*
			 * Show the measurements on screen
			 */
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Tau=");
			LCD_SetCursor(dev, 1, 0);
			LCD_Print(dev,"0,42524");
			break;
		case StatusType::cleaning:
			event_queue.push(std::make_unique<LedEvent::Reset>());
			event_queue.push(std::make_unique<LedEvent::Blue>());
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Cleaning...");
			break;
		case StatusType::abort:
			event_queue.push(std::make_unique<LedEvent::Reset>());
			event_queue.push(std::make_unique<LedEvent::Red>());
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Abort...");
			break;
		default:
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Error: invalid status");
			break;
	}
}
