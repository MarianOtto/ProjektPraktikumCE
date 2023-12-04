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
		double mResult;
	public:
		Status();
		void setResult(double result);
		double getResult();
		void changeStatus(StatusType type);
		StatusType getStatus();
};


#ifdef __cplusplus
}
#endif

#endif /* INC_STATUS_H_ */
