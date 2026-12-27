#include "CTicket.h"

CTicket::CTicket() : m_Id(""), m_Price(0), m_Showtime(nullptr), m_Row(0), m_Col(0), m_SoldAt("")
{
}

CTicket::CTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt)
    : m_Id(Id), m_Price(price), m_Showtime(showtime), m_Row(row), m_Col(col), m_SoldAt(soldAt)
{
    if (price < 0) {
        m_Price = 0;
    }
}

double CTicket::GetBasePrice() const
{
    return m_Price;
}

void CTicket::SetBasePrice(double price)
{
    if (price >= 0 ){
        m_Price = price;
    }
}

CMyString CTicket::GetId() const
{
    return m_Id;
}
CMyString CTicket::GetSoldAt() const
{
    return m_SoldAt;
}

CShowTime *CTicket::GetShowTime() const
{
    return m_Showtime;
}

int CTicket::GetRow() const
{
    return m_Row;
}

int CTicket::GetCol() const
{
    return m_Col;
}

void CTicket::PrintInfo() const
{
    std::cout << "Ticket ID: " << m_Id << '\n'
              << "Ticket kind: " << TicketLabel(GetKind()) << '\n';

    if (m_Showtime != nullptr)
    {
        const CMovie* movie = m_Showtime->GetMovie();
        if (movie != nullptr)
        {
            std::cout << "Movie title: " << movie->GetTitle() << '\n';
        }

        std::cout << "Show time ID: " << m_Showtime->GetId() << '\n'
            << "Start time: " << m_Showtime->GetStartTime() << '\n';
    }


    std::cout << "Row: " << m_Row + 1 << ", col: " << m_Col + 1 << '\n'
        << "Sold time: " << m_SoldAt << '\n'
        << "Base price: " << GetBasePrice() << '\n'
        << "Total: " << CalculatePrice() << '\n';
}

CMyString CTicket::ToFileString() const
{
    const char* kind = TicketLabel(GetKind());
    const CRoom* room = m_Showtime ? m_Showtime->GetShowRoom() : nullptr;
    if (!kind || !HasText(m_Id) || !HasText(m_SoldAt) || !IsPrice(m_Price) ||
        !room || !IsSeatInRoom(*room, m_Row, m_Col) || !HasText(m_Showtime->GetId()))
        return CMyString();
    return CMyString("TICKET,") + m_Id + "," + kind + "," +
        m_Showtime->GetId() + "," + NumberText(m_Row) + "," + NumberText(m_Col) +
        "," + NumberText(m_Price) + "," + m_SoldAt;
}

bool CTicket::FromFileString(const CMyString& line)
{
    Fields fields;
    int row;
    int col;
    double price;
    const TicketKind ticketKind = GetKind();
    const char* kind = TicketLabel(ticketKind);
    const bool isVip = ticketKind == TicketKind::VIP;
    const CRoom* room = m_Showtime ? m_Showtime->GetShowRoom() : nullptr;
    if (!SplitCsvFields(line, fields) || fields.GetSize() != (isVip ? 9 : 8) ||
        fields[0] != "TICKET" || !HasText(fields[1]) || !kind || fields[2] != kind ||
        !room || m_Showtime->GetId() != fields[3] ||
        !ReadNumber(fields[4], row) || !ReadNumber(fields[5], col) ||
        !IsSeatInRoom(*room, row, col) ||
        !ReadNumber(fields[6], price) || !IsPrice(price) || !HasText(fields[7]))
        return false;
    m_Id = fields[1];
    m_Row = row;
    m_Col = col;
    m_Price = price;
    m_SoldAt = fields[7];
    return true;
}