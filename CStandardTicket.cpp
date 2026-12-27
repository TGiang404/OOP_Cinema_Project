#include "CStandardTicket.h"

CStandardTicket::CStandardTicket() : CTicket()
{
}

CStandardTicket::CStandardTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt)
    : CTicket(Id, price, showtime, row, col, soldAt)
{
}

CStandardTicket::~CStandardTicket()
{
}

double CStandardTicket::CalculatePrice() const
{
    return GetBasePrice();
}

TicketKind CStandardTicket::GetKind() const
{
    return TicketKind::Standard;

}
