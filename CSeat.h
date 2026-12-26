#pragma once
#include "CMyString.h"

enum class SeatType
{
	Standard,
	VIP,
	Couple
};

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


