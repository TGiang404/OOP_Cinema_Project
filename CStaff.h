#pragma once
#include "CPerson.h"
#include "CinemaEnums.h"

class CStaff : public CPerson
{
public:
	CStaff();
	CStaff(CMyString Id, Shift shift);
	~CStaff() override;
	bool SetId(const CMyString& Id);
	Shift GetShift() const;
	bool SetShift(Shift shift);
private:
	CMyString m_StaffId;
	Shift m_Shift;
};

