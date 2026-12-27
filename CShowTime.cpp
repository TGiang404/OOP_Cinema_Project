#include "CShowTime.h"
#include "CTicket.h"
#include <iomanip>

CShowTime::CShowTime() : m_Id(""), m_StartTime(""), m_Room(nullptr), m_Movie(nullptr), m_roomInfor(0, 0)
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
    return row >= 0 && col >= 0 && row < m_roomInfor.first && col < m_roomInfor.second;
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
    const int colDigits = NumberText(m_roomInfor.second).Length();
    const int width = colDigits > 2 ? colDigits + 1 : 3;
    const int rowWidth = NumberText(m_roomInfor.first).Length() + 2;
    std::cout << std::setw(rowWidth) << ' ';
    for (int col = 0; col < m_roomInfor.second; ++col)
        std::cout << std::setw(width) << col + 1;
    std::cout << '\n';

    for (int row = 0; row < m_roomInfor.first; ++row)
    {
        std::cout << std::setw(rowWidth - 2) << row + 1 << "  ";
        for (int col = 0; col < m_roomInfor.second; ++col)
        {
            std::cout << std::setw(width);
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

CMyString CShowTime::GetStartTime() const
{
    return m_StartTime;
}

CRoom* CShowTime::GetShowRoom() const
{
    return m_Room;
}

CMyString CShowTime::ToFileString() const
{
    if (!m_Room || !m_Movie || !HasText(m_Id) || !HasText(m_StartTime) ||
        !HasText(m_Room->GetId()) || !HasText(m_Movie->GetId()))
        return CMyString();
    return CMyString("SHOWTIME,") + m_Id + "," + m_StartTime + "," +
        m_Room->GetId() + "," + m_Movie->GetId();
}

bool CShowTime::FromFileString(const CMyString& line)
{
    Fields fields;
    if (!SplitCsvFields(line, fields) || fields.GetSize() != 5 ||
        fields[0] != "SHOWTIME" || !HasText(fields[1]) || !HasText(fields[2]) ||
        !m_Room || m_Room->GetId() != fields[3] ||
        !m_Movie || m_Movie->GetId() != fields[4])
        return false;
    m_Id = fields[1];
    m_StartTime = fields[2];
    return true;
}