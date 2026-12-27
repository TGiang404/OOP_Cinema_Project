#pragma once
#include "CTicket.h"

class CStudentTicket : public CTicket
{
public:
	CStudentTicket();
	CStudentTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt);
	~CStudentTicket();
	double CalculatePrice() const override;
	TicketKind GetKind() const override;
};

