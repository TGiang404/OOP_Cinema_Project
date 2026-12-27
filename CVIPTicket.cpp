#include "CVIPTicket.h"

CVIPTicket::CVIPTicket() : CTicket(), m_VIPFee(0)
{
}

CVIPTicket::CVIPTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt, double vipFee)
    : CTicket(Id, price, showtime, row, col, soldAt), m_VIPFee(0)
{
    SetVipFee(vipFee);
}

CVIPTicket::~CVIPTicket()
{
}

double CVIPTicket::CalculatePrice() const
{
    return GetBasePrice() + m_VIPFee;
}

TicketKind CVIPTicket::GetKind() const
{
    return TicketKind::VIP;

}

void CVIPTicket::SetVipFee(const double& fee)
{
    if (IsPrice(fee))
        m_VIPFee = fee;
}

CMyString CVIPTicket::ToFileString() const
{
    CMyString line = CTicket::ToFileString();
    if (line.Length() == 0 || !IsPrice(m_VIPFee) || !IsPrice(CalculatePrice()))
        return CMyString();
    return line + "," + NumberText(m_VIPFee);
}

bool CVIPTicket::FromFileString(const CMyString& line)
{
    Fields fields;
    double fee;
    double price;
    if (!SplitCsvFields(line, fields) || fields.GetSize() != 9 ||
        !ReadNumber(fields[8], fee) || !IsPrice(fee) ||
        !ReadNumber(fields[6], price) || !IsPrice(price) ||
        !IsPrice(price + fee) || !CTicket::FromFileString(line))
        return false;
    m_VIPFee = fee;
    return true;
}