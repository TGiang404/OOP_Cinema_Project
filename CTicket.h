#pragma once
#include "CMyString.h"
#include "CShowTime.h"
#include "CRoom.h"
#include "CFileOutput.h"

class CTicket
{
public:
	CTicket();
	CTicket(CMyString Id, double price, CShowTime* showtime, int row, int col, CMyString soldAt);
	virtual ~CTicket() = default;

	double GetBasePrice() const;
	void SetBasePrice(double price);
	virtual double CalculatePrice() const = 0;
	virtual void PrintInfo() const;
	virtual CMyString ToFileString() const;
	virtual bool FromFileString(const CMyString& line);
	CMyString GetId() const;
	CMyString GetSoldAt() const;
	CShowTime* GetShowTime() const;
	int GetRow() const;
	int GetCol() const;
	virtual TicketKind GetKind() const = 0;
	

protected:
	CMyString m_Id;
	double m_Price;
	CShowTime* m_Showtime;
	int m_Row;
	int m_Col;
	CMyString m_SoldAt;
};

