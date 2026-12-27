#include "CRevenueReport.h"

CRevenueReport::CRevenueReport()
{
}

CRevenueReport::CRevenueReport(const CCinema& cinema) : m_Cinema(&cinema)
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
    if (!(from < to))
    {
        return 0.0;
    }

    const CMyArray<CTicket*>& tickets = m_Cinema->GetSoldTickets();
    double total = 0.0;

    for (int i = 0; i < tickets.GetSize(); i++)
    {
        const CTicket* ticket = tickets[i];
        if (ticket == nullptr)
        {
            continue;
        }

        const CMyString& soldAt = ticket->GetSoldAt();
        if (!(soldAt < from) && soldAt < to)
        {
            total += ticket->CalculatePrice();
        }
    }

    return total;
}
