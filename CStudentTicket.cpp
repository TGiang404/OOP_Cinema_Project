#include "CStudentTicket.h"

CStudentTicket::CStudentTicket() : CTicket()
{
}

CStudentTicket::CStudentTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt)
    : CTicket(Id, price, showtime, row, col, soldAt)
{
}

CStudentTicket::~CStudentTicket()
{
}

double CStudentTicket::CalculatePrice() const
{
    return GetBasePrice() * 0.8;
}

TicketKind CStudentTicket::GetKind() const
{
    return TicketKind::Student;

}
