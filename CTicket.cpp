#include "CTicket.h"

CTicket::CTicket() : m_Id(""), m_Price(0), m_Showtime(nullptr), m_Row(0), m_Col(0), m_SoldAt("")
{
}

CTicket::CTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt)
    : m_Id(Id), m_Price(price), m_Col(col), m_SoldAt(soldAt), m_Showtime(showtime)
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

void CTicket::PrintInfo() const
{
    std::cout << "Ticket ID: " << m_Id << '\n';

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