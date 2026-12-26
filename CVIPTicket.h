#pragma once
#include "CTicket.h"

class CVIPTicket : public CTicket
{
public:
	CVIPTicket();
	CVIPTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt, double vipFee);
	~CVIPTicket();
	double CalculatePrice() const override;
	CMyString ToFileString() const override;
	bool FromFileString(const CMyString& line) override;
private:
	double m_VIPFee;
};

