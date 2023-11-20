/*
 * Status.h
 *
 *  Created on: Nov 16, 2023
 *      Author: marian
 */

#ifndef INC_STATUS_H_
#define INC_STATUS_H_

enum class StatusType{
	idle = 0,
	processing,
	cleaning,
	abort
};

class Status{
	private:
		StatusType mStatus;
	public:
		Status();
		void changeStatus(StatusType type);
		int getStatus();
};


#endif /* INC_STATUS_H_ */
