#include "CRevenueReport.h"

CRevenueReport::CRevenueReport()
{
}

CRevenueReport::CRevenueReport(const CCinema& cinema)
{
}

CRevenueReport::~CRevenueReport()
{
}

double CRevenueReport::ByMovie(const CMyString& movieId) const
{
    const CMyArray<CTicket*>& tickets = m_Cinema->GetSoldTickets();
    double total = 0.0;

    for (int i = 0; i < tickets.GetSize(); i++)
    {
        const CTicket* ticket = tickets[i];
        const CShowTime* show = ticket != nullptr ? ticket->GetShowTime() : nullptr;
        const CMovie* movie = show != nullptr ? show->GetMovie() : nullptr;

        if (movie != nullptr && movie->GetId() == movieId)
        {
            total += ticket->CalculatePrice();
        }
    }

    return total;
}

double CRevenueReport::ByTicketKind(TicketKind kind) const
{
    const CMyArray<CTicket*>& tickets = m_Cinema->GetSoldTickets();
    double total = 0.0;

    for (int i = 0; i < tickets.GetSize(); i++)
    {
        const CTicket* ticket = tickets[i];
        if (ticket != nullptr && ticket->GetKind() == kind)
        {
            total += ticket->CalculatePrice();
        }
    }

    return total;
}

double CRevenueReport::BySaleTime(const CMyString& from, const CMyString& to) const
{
    return 0.0;
}
