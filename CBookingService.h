#pragma once

#include "CMyString.h"
#include "CCinema.h"
#include"CShowTime.h"
#include"CTicket.h"
#include "CStandardTicket.h"
#include "CVIPTicket.h"
#include "CStudentTicket.h"
#include "CRoom.h"
#include "CSeat.h"

enum class TicketKind
{
    Standard,
    VIP,
    Student
};

class CBookingService
{
public:
	CBookingService();
	CBookingService(CCinema* cinema);
	~CBookingService();
    bool SellTicket(const CMyString& showId, int row, int col, TicketKind kind, double basePrice, double vipFee, const CMyString& soldAt);
private:
    CCinema* m_Cinema;
    CTicket* CreateTicket(CShowTime& show, int row, int col, TicketKind kind, double basePrice, double vipFee, const CMyString& soldAt);
    CMyString GenTicketID() const;
};

