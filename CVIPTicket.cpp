#include "CVIPTicket.h"

CVIPTicket::CVIPTicket() : CTicket(), m_VIPFee(0)
{
}

CVIPTicket::CVIPTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt, double vipFee)
    : CTicket(Id, price, showtime, row, col, soldAt)
{
    if (vipFee >= 0) {
        m_VIPFee = vipFee;
    }
}

CVIPTicket::~CVIPTicket()
{
}

double CVIPTicket::CalculatePrice() const
{
    return GetBasePrice() + m_VIPFee;
}

CMyString CVIPTicket::ToFileString() const
{
    return CMyString();
}

bool CVIPTicket::FromFileString(const CMyString& line)
{
    return false;
}
