/*
 * Status.cpp
 *
 *  Created on: Nov 16, 2023
 *      Author: marian
 */

#include <Status.h>

Status::Status()
:mStatus(StatusType::idle)
{
}

void Status::changeStatus(StatusType type)
{
	mStatus = type;
}

StatusType Status::getStatus()
{
	return mStatus;
}
