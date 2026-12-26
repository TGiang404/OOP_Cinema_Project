#pragma once
#include "CMyArray.h"
#include "CMyString.h"
#include "CRoom.h"
#include"CCustomer.h"
#include "CTicket.h"
#include "CShowTime.h"

class CCinema
{
public:
	CCinema();
	~CCinema();

	bool AddMovie(CMovie* movie);
	bool EditMovieTitle(const CMyString& id, const CMyString& title);
	bool RemoveMovie(const CMyString& id);
	CMyArray<CMovie*> FindMoviesByTitle(const CMyString& text) const;

	bool AddRoom(CRoom* room);
	bool AddCustomer(CCustomer* customer);
	bool Schedule(const CMyString& movieId, const CMyString& roomId, const CMyString& showId, const CMyString& startTime);
	CShowTime* FindShowtime(const CMyString& id);

	bool RecordSale(CTicket* ticket);
	const CMyArray<CTicket*>& GetSoldTickets() const;

private:
	CMyArray<CMovie*> m_Movies;
	CMyArray<CRoom*> m_Rooms;
	CMyArray<CCustomer*> m_Customers;
	CMyArray<CShowTime*> m_Showtimes;
	CMyArray<CTicket*> m_SoldTickets;
};

