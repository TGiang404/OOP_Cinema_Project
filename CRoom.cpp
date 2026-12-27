#include "CRoom.h"

bool IsSeatInRoom(const CRoom& room, int row, int col)
{
    const auto size = room.GetRoom();
    return row >= 0 && row < size.first && col >= 0 && col < size.second;
}

CRoom::CRoom() : m_SeatGrid(CMyMatrix<CSeat> ())
{
}

CRoom::CRoom(int rows, int cols) :m_SeatGrid(CMyMatrix<CSeat> (rows, cols))
{
}

CRoom::~CRoom()
{
}

const CSeat& CRoom::GetSeat(int row, int col) const
{
	return m_SeatGrid.GetAt(row, col);
}

pair<int, int> CRoom::GetRoom() const
{
	pair<int, int> x = { m_SeatGrid.GetRows(), m_SeatGrid.GetCols() };
	return x;
}

CMyString CRoom::GetId() const
{
    return m_Id;
}

bool CRoom::SetId(const CMyString & id)
{
    CMyString newId = id.Trim();
    if (newId.Length() == 0)
    {
        return false;
    }

    m_Id = newId;
    return true;
}

bool CRoom::SetSeatType(int row, int col, SeatType type)
{
    if (!IsSeatInRoom(*this, row, col) || !SeatLabel(type))
        return false;
    CSeat seat = GetSeat(row, col);
    seat.SetSeatType(type);
    m_SeatGrid.SetAt(row, col, seat);
    return true;
}