#include "CBookingService.h"
#include <cmath>
#include <limits>

CBookingService::CBookingService()
{
}

CBookingService::CBookingService(CCinema* cinema) : m_Cinema(cinema)
{
}

CBookingService::~CBookingService()
{
}

bool CBookingService::SellTicket(const CMyString& showId, int row, int col, TicketKind kind, double basePrice, double vipFee, const CMyString& soldAt)
{
    if (m_Cinema == nullptr)
    {
        return false;
    }

    CShowTime* show = m_Cinema->FindShowtime(showId);
    CRoom* room = show != nullptr ? show->GetShowRoom() : nullptr;
    if (!room || !IsSeatInRoom(*room, row, col) || !HasText(soldAt) ||
        !std::isfinite(basePrice) || basePrice < 0.0)
    {
        return false;
    }

    const bool isVipTicket = kind == TicketKind::VIP;
    if (room->GetSeat(row, col).IsVIP() != isVipTicket ||
        (isVipTicket && (!std::isfinite(vipFee) || vipFee < 0.0)))
    {
        return false;
    }

    const CMyArray<CTicket*>& soldTickets = m_Cinema->GetSoldTickets();
    for (int i = 0; i < soldTickets.GetSize(); ++i)
    {
        const CTicket* sold = soldTickets[i];
        if (sold->GetShowTime() == show &&
            sold->GetRow() == row && sold->GetCol() == col)
        {
            return false;
        }
    }

    CTicket* ticket = nullptr;

    bool booked = false;

    try
    {
        ticket = CreateTicket(*show, row, col, kind, basePrice, vipFee, soldAt);
        if (ticket == nullptr)
        {
            return false;
        }

        const double total = ticket->CalculatePrice();
        if (!std::isfinite(total) || total < 0.0)
        {
            delete ticket;
            return false;
        }

        std::cout << "Total: " << total << " VND\n"
            << "Confirm payment (y/n): ";


        char answer = '\0';
        std::cin >> answer;
        if (std::cin)
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (answer != 'y' && answer != 'Y')
        {
            delete ticket;
            return false;
        }

        booked = show->BookSeat(row, col);
        if (!booked)
        {
            delete ticket;
            return false;
        }

        if (!m_Cinema->RecordSale(ticket))
        {
            show->CancelSeat(row, col);
            delete ticket;
            return false;
        }
    }
    catch (...)
    {
        if (booked)
        {
            show->CancelSeat(row, col);
        }
        delete ticket;
        throw;
    }
    ticket->PrintInfo();
    return true;
}

CTicket* CBookingService::CreateTicket(CShowTime& show, int row, int col, TicketKind kind, double basePrice, double vipFee, const CMyString& soldAt)
{
    
    CMyString id = GenTicketID();
    switch (kind)
    {
    case TicketKind::Standard:
        return new CStandardTicket(id, basePrice, &show, row, col, soldAt);
    case TicketKind::VIP:
        return new CVIPTicket(id, basePrice, &show, row, col, soldAt, vipFee);
    case TicketKind::Student:
        return new CStudentTicket(id, basePrice, &show, row, col, soldAt);
    }
    return nullptr;
}

CMyString CBookingService::GenTicketID() const
{
    int number = m_Cinema->GetSoldTickets().GetSize() + 1;
    if (number > 9999999)
    {
        return CMyString("");
    }

    CMyString digits("0123456789");
    CMyString id("");

    for (int i = 0; i < 7; ++i)
    {
        id = digits.SubString(number % 10, 1) + id;
        number /= 10;
    }

    return CMyString("TK") + id;
}
