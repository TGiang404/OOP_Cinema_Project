#include "CRoom.h"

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
