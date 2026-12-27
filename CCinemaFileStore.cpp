#include "CCinemaFileStore.h"

#include "C2DMovie.h"
#include "C3DMovie.h"
#include "CCinema.h"
#include "CFileOutput.h"
#include "CinemaEnums.h"
#include "CStandardTicket.h"
#include "CStudentTicket.h"
#include "CVIPTicket.h"

#include <fstream>
#include <locale>
#include <memory>

namespace
{
bool ReadCsvRecord(std::istream& input, CMyString& line)
{
    CMyArray<char> bytes;
    bool quoted = false;
    char ch;
    while (input.get(ch))
    {
        if (ch == '\0')
            return false;
        if (ch == '\n' && !quoted)
        {
            if (!bytes.IsEmpty() && bytes[bytes.GetSize() - 1] == '\r')
                bytes.RemoveAt(bytes.GetSize() - 1);
            break;
        }
        if (ch == '"')
            quoted = !quoted;
        bytes.PushBack(ch);
    }
    if (quoted || (!input && (!input.eof() || bytes.IsEmpty())))
        return false;

    bytes.PushBack('\0');
    line = CMyString(&bytes[0]);
    return true;
}

template <typename T>
void WriteRecords(std::ostream& output, const CMyArray<T*>& items)
{
    for (int i = 0; i < items.GetSize(); ++i)
        output << items[i]->ToFileString() << "\r\n";
}

void WriteRoom(std::ostream& output, const CRoom& room)
{
    const auto size = room.GetRoom();
    output << "ROOM," << room.GetId() << ',' << size.first << ',' << size.second;
    for (int row = 0; row < size.first; ++row)
    {
        for (int col = 0; col < size.second; ++col)
            output << ',' << SeatLabel(room.GetSeat(row, col).GetSeatType());
    }
    output << "\r\n";
}

template <typename T>
T* FindById(const CMyArray<T*>& items, const CMyString& id)
{
    for (int i = 0; i < items.GetSize(); ++i)
    {
        if (items[i]->GetId() == id)
            return items[i];
    }
    return nullptr;
}

std::unique_ptr<CRoom> ReadRoom(const Fields& fields)
{
    int rows;
    int cols;
    if (fields.GetSize() < 5 ||
        !ReadNumber(fields[2], rows) || !ReadNumber(fields[3], cols) ||
        rows <= 0 || cols <= 0)
        return nullptr;

    const int seats = fields.GetSize() - 4;
    if (seats % cols != 0 || seats / cols != rows)
        return nullptr;

    std::unique_ptr<CRoom> room(new CRoom(rows, cols));
    if (!room->SetId(fields[1]))
        return nullptr;
    for (int i = 0; i < seats; ++i)
    {
        SeatType type;
        if (!ReadSeatType(fields[i + 4], type) ||
            !room->SetSeatType(i / cols, i % cols, type))
            return nullptr;
    }
    return room;
}

bool ReadMovie(const CMyString& line, const Fields& fields, CCinema& cinema)
{
    if (fields.GetSize() < 3)
        return false;
    std::unique_ptr<CMovie> movie;
    if (fields[2] == "2D")
        movie.reset(new C2DMovie());
    else if (fields[2] == "3D")
        movie.reset(new C3DMovie());
    else
        return false;

    if (!movie->FromFileString(line) || !cinema.AddMovie(movie.get()))
        return false;
    movie.release();
    return true;
}

std::unique_ptr<CTicket> ReadTicket(const CMyString& line, const Fields& fields, CCinema& cinema)
{
    if (fields.GetSize() < 4)
        return nullptr;
    CShowTime* show = cinema.FindShowtime(fields[3]);
    if (!show)
        return nullptr;

    std::unique_ptr<CTicket> ticket;
    if (fields[2] == "Standard")
        ticket.reset(new CStandardTicket("", 0.0, show, 0, 0, ""));
    else if (fields[2] == "Student")
        ticket.reset(new CStudentTicket("", 0.0, show, 0, 0, ""));
    else if (fields[2] == "VIP")
        ticket.reset(new CVIPTicket("", 0.0, show, 0, 0, "", 0.0));
    else
        return nullptr;

    if (!ticket->FromFileString(line))
        return nullptr;
    return ticket;
}
}

CCinemaFileStore::CCinemaFileStore(const CMyString& path) : m_Path(path)
{
}

bool CCinemaFileStore::Save(const CCinema& cinema) const
{
    if (m_Path.Length() == 0)
        return false;
    std::ofstream output(&m_Path[0], std::ios::binary | std::ios::trunc);
    if (!output)
        return false;

    output.imbue(std::locale::classic());
    output << "CINECORE,1\r\n";
    WriteRecords(output, cinema.GetMovies());
    WriteRecords(output, cinema.GetCustomers());
    const auto& rooms = cinema.GetRooms();
    for (int i = 0; i < rooms.GetSize(); ++i)
        WriteRoom(output, *rooms[i]);
    WriteRecords(output, cinema.GetShowtimes());
    WriteRecords(output, cinema.GetSoldTickets());
    output << "END\r\n";
    output.close();
    return static_cast<bool>(output);
}

bool CCinemaFileStore::Load(CCinema& cinema) const
{
    if (m_Path.Length() == 0)
        return false;
    std::ifstream input(&m_Path[0], std::ios::binary);
    CMyString line;
    if (!ReadCsvRecord(input, line) || line != "CINECORE,1")
        return false;

    cinema.ClearRecords();

    while (ReadCsvRecord(input, line))
    {
        if (line == "END")
            return true;

        Fields fields;
        if (!SplitCsvFields(line, fields) || fields.IsEmpty())
            return false;

        if (fields[0] == "MOVIE")
        {
            if (!ReadMovie(line, fields, cinema))
                return false;
        }
        else if (fields[0] == "CUSTOMER")
        {
            std::unique_ptr<CCustomer> customer(new CCustomer());
            if (!customer->FromFileString(line) || !cinema.AddCustomer(customer.get()))
                return false;
            customer.release();
        }
        else if (fields[0] == "ROOM")
        {
            std::unique_ptr<CRoom> room = ReadRoom(fields);
            if (!room || !cinema.AddRoom(room.get()))
                return false;
            room.release();
        }
        else if (fields[0] == "SHOWTIME")
        {
            if (fields.GetSize() != 5 || cinema.FindShowtime(fields[1]))
                return false;

            CRoom* room = FindById(cinema.GetRooms(), fields[3]);
            CMovie* movie = FindById(cinema.GetMovies(), fields[4]);
            if (!room || !movie)
                return false;

            std::unique_ptr<CShowTime> show(new CShowTime(fields[1], fields[2], *room, *movie));
            if (!show->FromFileString(line))
                return false;
            cinema.SetShowtime(show.get());
            show.release();
        }
        else if (fields[0] == "TICKET")
        {
            std::unique_ptr<CTicket> ticket = ReadTicket(line, fields, cinema);
            if (!ticket || FindById(cinema.GetSoldTickets(), ticket->GetId()) ||
                !ticket->GetShowTime()->BookSeat(ticket->GetRow(), ticket->GetCol()))
                return false;
            cinema.SetSoldTicket(ticket.get());
            ticket.release();
        }
        else
        {
            return false;
        }
    }
    return false;
}
