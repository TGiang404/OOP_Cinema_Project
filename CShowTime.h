#pragma once
#include "CMyString.h"
#include "CRoom.h"
#include "CMovie.h"
#include "CMyMatrix.h"
#include "ISerializable.h"
#include "CFileOutput.h"

class CShowTime : public ISerializable
{
public:
	CShowTime();
	CShowTime(CMyString Id, CMyString start, CRoom &room, CMovie &movie);
	~CShowTime();
	bool IsValidSeat(int row, int col) const;
	bool BookSeat(int row, int col);
	bool CancelSeat(int row, int col);
	void DisplaySeats() const;
	virtual CMyString ToFileString() const;
	virtual bool FromFileString(const CMyString& line);
	CMovie* GetMovie() const;
	CMyString GetId() const;
	CMyString GetStartTime() const;
	CRoom* GetShowRoom() const;

private:
	CMyString m_Id;
	CMyString m_StartTime;
	CRoom* m_Room;
	CMovie* m_Movie;
	pair<int, int> m_roomInfor;
	CMyMatrix<bool> m_Booked;
};


