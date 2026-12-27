#pragma once
#include "CTicket.h"

class CStandardTicket : public CTicket
{
public:
	CStandardTicket();
	CStandardTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt);
	~CStandardTicket();
	double CalculatePrice() const override;
	TicketKind GetKind() const override;
private:

};
