#include "CShowTime.h"
#include "CTicket.h"

CShowTime::CShowTime() : m_Id(""), m_StartTime(""), m_Room(nullptr), m_Movie(nullptr), m_Booked(CMyMatrix<bool> ()), m_roomInfor(m_Room->GetRoom())
{
}

CShowTime::CShowTime(CMyString Id, CMyString start, CRoom &room, CMovie &movie)
    : m_Id(Id), m_StartTime(start), m_Room(&room), m_Movie(&movie), m_roomInfor(m_Room->GetRoom())
{

    m_Booked.Resize(m_roomInfor.first, m_roomInfor.second);
    for (int row = 0; row < m_roomInfor.first; row++)
    {
        for (int col = 0; col < m_roomInfor.second; col++)
        {
            m_Booked.SetAt(row, col, false);
        }
    }
}

CShowTime::~CShowTime()
{
}

bool CShowTime::IsValidSeat(int row, int col) const
{
    return row >= 0 && col >= 0 && row < m_roomInfor.first && m_roomInfor.second;
}

bool CShowTime::BookSeat(int row, int col)
{
    if (!IsValidSeat(row, col) || m_Booked.GetAt(row, col)) {
        return false;
    }

    m_Booked.SetAt(row, col, true);
    return true;
}

bool CShowTime::CancelSeat(int row, int col)
{
    if (!IsValidSeat(row, col) || !m_Booked.GetAt(row, col))
    {
        return false;
    }

    m_Booked.SetAt(row, col, false);
    return true;
}

void CShowTime::DisplaySeats() const
{
    for (int row = 0; row < m_roomInfor.first; row++)
    {
        for (int col = 0; col < m_roomInfor.second; col++)
        {
            if (m_Booked.GetAt(row, col))
                std::cout << "[X]";
            else if (m_Room->GetSeat(row, col).IsVIP())
                std::cout << "[V]";
            else
                std::cout << "[O]";
        }
        std::cout << '\n';
    }
}

CMovie* CShowTime::GetMovie() const
{
    return m_Movie;
}

CMyString CShowTime::GetId() const
{
    return m_Id;
}

CShowTime* CTicket::GetShowTime() const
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

CMyString CShowTime::GetStartTime() const
{
    return m_StartTime;
}

CRoom* CShowTime::GetShowRoom() const
{
    return m_Room;
}
