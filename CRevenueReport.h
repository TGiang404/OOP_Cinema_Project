#pragma once

#include "CCinema.h"
#include "CMovie.h"
#include "CShowtime.h"
#include "CTicket.h"
#include "CBookingService.h"

class CRevenueReport
{
public:
	CRevenueReport();
	CRevenueReport(const CCinema& cinema);
	~CRevenueReport();

	double ByMovie(const CMyString& movieId) const;
	double ByTicketKind(TicketKind kind) const;
	double BySaleTime(const CMyString& from, const CMyString& to) const;
private:
	const CCinema* m_Cinema;
};
