#pragma once
#include "CMyString.h"
#include "CMyMatrix.h"
#include "CSeat.h"



class CRoom
{
public:
	CRoom();
	CRoom(int rows, int cols);
	~CRoom();
	const CSeat& GetSeat(int row, int col) const;
	pair<int, int> GetRoom() const;
	CMyString GetId() const;
	bool SetId(const CMyString& id);
	bool SetSeatType(int row, int col, SeatType type);
private:
	CMyString m_Id;
	CMyMatrix<CSeat> m_SeatGrid;
};

bool IsSeatInRoom(const CRoom& room, int row, int col);