/*
 * LedEvent.h
 *
 *  Created on: Nov 23, 2023
 *      Author: calvin
 */

#ifndef INC_LEDEVENT_H_
#define INC_LEDEVENT_H_
#include "AbstractEvent.h"

namespace LedEvent {

class Green : public AbstractEvent {
public:
	Green();
	virtual ~Green();

	void execute() override;
};

class GreenBlinking : public AbstractEvent {
public:
	GreenBlinking();
	virtual ~GreenBlinking();

	void execute() override;
};

class Blue : public AbstractEvent {
public:
	Blue();
	virtual ~Blue();

	void execute() override;
};

class Red : public AbstractEvent {
public:
	Red();
	virtual ~Red();

	void execute() override;
};

class Reset : public AbstractEvent {
public:
	Reset();
	virtual ~Reset();

	void execute() override;
};
}

#endif /* INC_LEDEVENT_H_ */
