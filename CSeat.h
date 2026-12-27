#pragma once
#include "CMyString.h"

#include "CinemaEnums.h"

class CSeat
{
public:
	CSeat();
	~CSeat();
	SeatType GetSeatType() const;
	void SetSeatType(SeatType type);
	bool IsVIP() const;
private:
	SeatType m_SeatType;
};


