/*
 * StatusChangedEvent.cpp
 *
 *  Created on: Nov 29, 2023
 *      Author: marian
 */

#include "StatusChangedEvent.h"
#include "Status.h"
#include "lcd.h"

extern Status status;
extern LCD_HandleTypeDef hlcd;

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
			//LED Event
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Idle...");
			break;
		case StatusType::processing:
			//LED Event
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Processing...");
			break;
		case StatusType::display:
			/*
			 * Show the measurements on screen
			 */
			break;
		case StatusType::cleaning:
			//LED Event
			LCD_Clear(dev);
			LCD_SetCursor(dev, 0, 0);
			LCD_Print(dev, "Cleaning...");
			break;
		case StatusType::abort:
			//LED Event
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
