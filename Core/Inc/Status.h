/*
 * Status.h
 *
 *  Created on: Nov 16, 2023
 *      Author: marian
 */

#ifndef INC_STATUS_H_
#define INC_STATUS_H_

#ifdef __cplusplus
extern "C"
{
#endif

enum class StatusType{
	idle = 0,
	processing,
	display,
	cleaning,
	abort
};

class Status{
	private:
		StatusType mStatus;
		float tau;
	public:
		Status();
		void changeStatus(StatusType type);
		void setTau(float tau);
		StatusType getStatus();
		float getTau();
};


#ifdef __cplusplus
}
#endif

#endif /* INC_STATUS_H_ */
