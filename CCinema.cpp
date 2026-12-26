#include "CCinema.h"

namespace
{
template <typename T>
int FindIndexById(const CMyArray<T*>& items, const CMyString& id)
{
    for (int i = 0; i < items.GetSize(); ++i)
    {
        if (items[i]->GetId() == id)
        {
            return i;
        }
    }
    return -1;
}

template <typename T>
bool AddById(CMyArray<T*>& items, T* item)
{
    if (item == nullptr || item->GetId().Trim().Length() == 0 ||
        FindIndexById(items, item->GetId()) >= 0)
    {
        return false;
    }

    items.PushBack(item);
    return true;
}

template <typename T>
void DeleteItems(CMyArray<T*>& items)
{
    for (int i = 0; i < items.GetSize(); ++i)
    {
        delete items[i];
    }
}
}


CCinema::CCinema()
{
}

CCinema::~CCinema()
{
    DeleteItems(m_SoldTickets);
    DeleteItems(m_Showtimes);
    DeleteItems(m_Rooms);
    DeleteItems(m_Movies);
    DeleteItems(m_Customers);
}

bool CCinema::AddMovie(CMovie* movie)
{
	return AddById(m_Movies, movie);
}

bool CCinema::EditMovieTitle(const CMyString& id, const CMyString& title)
{
    int index = FindIndexById(m_Movies, id);
    return index >= 0 && m_Movies[index]->SetTitle(title);
}

bool CCinema::RemoveMovie(const CMyString& id)
{
    int index = FindIndexById(m_Movies, id);
    if (index < 0)
    {
        return false;
    }

    CMovie* movie = m_Movies[index];
    for (int i = 0; i < m_Showtimes.GetSize(); ++i)
    {
        if (m_Showtimes[i]->GetMovie() == movie)
        {
            return false;
        }
    }

    m_Movies.RemoveAt(index);
    delete movie;
    return true;
}

CMyArray<CMovie*> CCinema::FindMoviesByTitle(const CMyString& text) const
{
    CMyArray<CMovie*> matches;
    CMyString keyword = text.Trim();

    for (int i = 0; i < m_Movies.GetSize(); ++i)
    {
        CMovie* movie = m_Movies[i];
        if (keyword.Length() == 0 || movie->GetTitle().Find(keyword) >= 0)
        {
            matches.PushBack(movie);
        }
    }
    return matches;
}

bool CCinema::AddRoom(CRoom* room)
{
	return AddById(m_Rooms, room);
}

bool CCinema::AddCustomer(CCustomer* customer)
{
	return AddById(m_Customers, customer);
}

bool CCinema::Schedule(const CMyString& movieId, const CMyString& roomId, const CMyString& showId, const CMyString& startTime)
{
	return false;
}

CShowTime* CCinema::FindShowtime(const CMyString& id)
{
    const int index = FindIndexById(m_Showtimes, id);
    return index >= 0 ? m_Showtimes[index] : nullptr;
}

bool CCinema::RecordSale(CTicket* ticket)
{
    if (ticket == nullptr || ticket->GetId().Trim().Length() == 0)
    {
        return false;
    }

    CShowTime* show = ticket->GetShowTime();
    if (show == nullptr || FindShowtime(show->GetId()) != show)
    {
        return false;
    }

    int row = ticket->GetRow();
    int col = ticket->GetCol();
    CRoom* room = show->GetRoom();
    pair<int, int> roomInfor = room->GetRoom();
    if (row < 0 || row >= roomInfor.first || col < 0 || col >= roomInfor.second)
    {
        return false;
    }

    for (int i = 0; i < m_SoldTickets.GetSize(); ++i)
    {
        const CTicket* sold = m_SoldTickets[i];
        if (sold->GetId() == ticket->GetId() ||
            (sold->GetShowTime() == show && sold->GetRow() == row && sold->GetCol() == col))
        {
            return false;
        }
    }

    try
    {
        m_SoldTickets.PushBack(ticket);
    }
    catch (const std::bad_alloc&)
    {
        return false;
    }
}

const CMyArray<CTicket*>& CCinema::GetSoldTickets() const
{
    return m_SoldTickets;
}
