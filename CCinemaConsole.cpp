#include "C2DMovie.h"
#include "C3DMovie.h"
#include "CBookingService.h"
#include "CCinemaFileStore.h"
#include "CRevenueReport.h"

#include <ctime>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <memory>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#else
#include <cerrno>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace
{
void ClearScreen()
{
    std::cout.flush();
#ifdef _WIN32
    const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (!GetConsoleScreenBufferInfo(output, &info))
        return;

    const auto& window = info.srWindow;
    const DWORD width = window.Right - window.Left + 1;
    for (SHORT row = window.Top; row <= window.Bottom; ++row)
    {
        const COORD start = { window.Left, row };
        DWORD written;
        FillConsoleOutputCharacterW(output, L' ', width, start, &written);
        FillConsoleOutputAttribute(output, info.wAttributes, width, start, &written);
    }
    const COORD origin = { window.Left, window.Top };
    SetConsoleCursorPosition(output, origin);
#else
    if (isatty(STDOUT_FILENO))
        std::cout << "\x1b[2J\x1b[H" << std::flush;
#endif
}

void Heading(const char* title)
{
    std::cout << "\n============================================================\n"
              << "  " << title
              << "\n============================================================\n";
}

CMyString ReadLine(const char* prompt)
{
    std::cout << prompt;
    CMyArray<char> bytes;
    char ch;
    while (std::cin.get(ch) && ch != '\n')
        bytes.PushBack(ch);
    bytes.PushBack('\0');
    return CMyString(&bytes[0]).Trim();
}

CMyString ReadText(const char* prompt, bool allowComma = false)
{
    while (std::cin)
    {
        const CMyString text = ReadLine(prompt);
        if (HasText(text) && text.Find("\"") < 0 &&
            (allowComma || text.Find(",") < 0))
            return text;

        if (std::cin)
            std::cout << (allowComma ? "Enter a value without double quotes.\n"
                                    : "Enter a value without commas or double quotes.\n");
    }
    return CMyString();
}

int ReadInt(const char* prompt, int min, int max)
{
    while (std::cin)
    {
        int value;
        if (ReadNumber(ReadLine(prompt), value) && value >= min && value <= max)
            return value;
        if (std::cin)
            std::cout << "Enter a whole number from " << min << " to " << max << ".\n";
    }
    return min;
}

int ReadMenuChoice(int lastOption)
{
    const int choice = ReadInt("Select: ", 0, lastOption);
    if (std::cin)
        ClearScreen();
    return choice;
}

template <std::size_t N>
int SelectAction(const char* title, const char* const (&actions)[N])
{
    Heading(title);
    for (std::size_t index = 0; index < N; ++index)
        std::cout << "  " << index + 1 << ". " << actions[index] << '\n';
    std::cout << "  0. Back\n";

    const int choice = ReadMenuChoice(static_cast<int>(N));
    if (choice != 0)
        Heading(actions[choice - 1]);
    return choice;
}

double ReadPrice(const char* prompt)
{
    while (std::cin)
    {
        double price;
        if (ReadNumber(ReadLine(prompt), price) && IsPrice(price))
            return price;
        if (std::cin)
            std::cout << "Enter a non-negative price. Use a decimal point for fractional amounts.\n";
    }
    return 0;
}

bool ParseTime(const CMyString& text)
{
    if (text.Length() != 16)
        return false;
    const CMyString format("0000-00-00 00:00");
    for (int i = 0; i < format.Length(); ++i)
    {
        if (format[i] == '0' ? text[i] < '0' || text[i] > '9' : text[i] != format[i])
            return false;
    }

    int year, month, day, hour, minute;
    ReadNumber(text.SubString(0, 4), year);
    ReadNumber(text.SubString(5, 2), month);
    ReadNumber(text.SubString(8, 2), day);
    ReadNumber(text.SubString(11, 2), hour);
    ReadNumber(text.SubString(14, 2), minute);

    if (year == 0 || month < 1 || month > 12 || hour > 23 || minute > 59)
        return false;
    const bool leapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    int daysInMonth = 31;
    switch (month)
    {
    case 2: daysInMonth = leapYear ? 29 : 28; break;
    case 4: case 6: case 9: case 11: daysInMonth = 30; break;
    }
    return day >= 1 && day <= daysInMonth;
}

CMyString ReadTime(const char* prompt)
{
    while (std::cin)
    {
        const CMyString text = ReadLine(prompt);
        if (ParseTime(text))
            return text;
        if (std::cin)
            std::cout << "Enter a valid date and time in YYYY-MM-DD HH:MM format.\n";
    }
    return CMyString();
}

CMyString TwoDigits(int number)
{
    return CMyString(number < 10 ? "0" : "") + NumberText(number);
}

CMyString CurrentTime()
{
    const std::time_t now = std::time(nullptr);
#ifdef _MSC_VER
    std::tm local{};
    if (localtime_s(&local, &now) != 0)
        throw std::runtime_error("Could not read the system time.");
#else
    const std::tm* converted = std::localtime(&now);
    if (!converted)
        throw std::runtime_error("Could not read the system time.");
    const std::tm& local = *converted;
#endif

    return NumberText(local.tm_year + 1900) + "-" + TwoDigits(local.tm_mon + 1) +
        "-" + TwoDigits(local.tm_mday) + " " + TwoDigits(local.tm_hour) +
        ":" + TwoDigits(local.tm_min);
}

TicketKind ReadTicketKind()
{
    std::cout << "  1. Standard    2. VIP    3. Student\n";
    switch (ReadInt("Ticket type: ", 1, 3))
    {
    case 2: return TicketKind::VIP;
    case 3: return TicketKind::Student;
    default: return TicketKind::Standard;
    }
}

CardTier ReadCardTier()
{
    std::cout << "  1. Standard    2. Silver    3. Gold\n";
    switch (ReadInt("Card tier: ", 1, 3))
    {
    case 2: return CardTier::Silver;
    case 3: return CardTier::Gold;
    default: return CardTier::Standard;
    }
}

template <typename T>
T* FindById(const CMyArray<T*>& records, const CMyString& id)
{
    for (int i = 0; i < records.GetSize(); ++i)
        if (records[i]->GetId() == id)
            return records[i];
    return nullptr;
}

const TicketKind ticketKinds[] = { TicketKind::Standard, TicketKind::VIP, TicketKind::Student };

struct TicketPrice
{
    CMyString movieId;
    double base;
    double vipFee;

    double Total(TicketKind kind) const
    {
        switch (kind)
        {
        case TicketKind::Standard:
            return CStandardTicket("", base, nullptr, 0, 0, "").CalculatePrice();
        case TicketKind::VIP:
            return CVIPTicket("", base, nullptr, 0, 0, "", vipFee).CalculatePrice();
        case TicketKind::Student:
            return CStudentTicket("", base, nullptr, 0, 0, "").CalculatePrice();
        }
        return 0;
    }
};

class TicketPrices
{
public:
    const TicketPrice* Find(const CMyString& movieId) const
    {
        const int index = FindIndex(movieId);
        return index < 0 ? nullptr : &m_Prices[index];
    }

    void Set(const TicketPrice& price)
    {
        const int index = FindIndex(price.movieId);
        if (index < 0)
            m_Prices.PushBack(price);
        else
            m_Prices[index] = price;
    }

    void RemoveMovie(const CMyString& movieId)
    {
        const int index = FindIndex(movieId);
        if (index >= 0)
            m_Prices.RemoveAt(index);
    }

    bool Save(const CMyString& path) const
    {
        std::ofstream output(&path[0], std::ios::binary | std::ios::app);
        if (!output)
            return false;

        output << "TICKET_PRICES,2\r\n";
        for (int i = 0; i < m_Prices.GetSize(); ++i)
        {
            const TicketPrice& price = m_Prices[i];
            // Movie IDs may come from quoted CSV fields in existing files.
            output << "PRICE,\"";
            for (int j = 0; j < price.movieId.Length(); ++j)
            {
                if (price.movieId[j] == '"')
                    output << '"';
                output << price.movieId[j];
            }
            output << "\",Standard," << NumberText(price.base) << ','
                   << NumberText(price.vipFee) << "\r\n";
        }
        output << "END_TICKET_PRICES\r\n";
        output.close();
        return static_cast<bool>(output);
    }

    bool Load(const CMyString& path, const CCinema& cinema)
    {
        std::ifstream input(&path[0], std::ios::binary);
        CMyString record;
        // The existing file store reads up to END. Prices follow that marker
        // so older files and readers can still work with the cinema records.
        do
        {
            if (!ReadRecord(input, record))
                return false;
        } while (record != "END");

        if (input.peek() == std::char_traits<char>::eof())
            return input.eof() && !input.bad();
        if (!ReadRecord(input, record))
            return false;
        const bool legacy = record == "TICKET_PRICES,1";
        if (!legacy && record != "TICKET_PRICES,2")
            return false;

        while (ReadRecord(input, record))
        {
            if (record == "END_TICKET_PRICES")
                return input.peek() == std::char_traits<char>::eof() && input.eof() && !input.bad();

            Fields fields;
            if (!SplitCsvFields(record, fields) || fields.GetSize() != 5 || fields[0] != "PRICE")
                return false;
            if (!FindById(cinema.GetMovies(), fields[1]))
                return false;

            TicketPrice price{ fields[1], 0.0, 0.0 };
            if (!ReadNumber(fields[3], price.base) || !IsPrice(price.base) ||
                !ReadNumber(fields[4], price.vipFee) || !IsPrice(price.vipFee))
                return false;

            // Version 1 could include independent prices for VIP and Student.
            if (legacy && (fields[2] == "VIP" || fields[2] == "Student"))
                continue;
            if (fields[2] != "Standard" || (legacy && price.vipFee != 0.0) ||
                !IsPrice(price.Total(TicketKind::VIP)) || Find(price.movieId))
                return false;
            Set(price);
        }
        return false;
    }

private:
    static bool ReadRecord(std::istream& input, CMyString& record)
    {
        CMyArray<char> bytes;
        bool quoted = false;
        char ch;
        while (input.get(ch))
        {
            if (ch == '\0')
                return false;
            if (ch == '\n' && !quoted)
                break;
            if (ch == '"')
                quoted = !quoted;
            bytes.PushBack(ch);
        }
        if (quoted || input.bad() || (!input && bytes.IsEmpty()))
            return false;
        if (!bytes.IsEmpty() && bytes[bytes.GetSize() - 1] == '\r')
            bytes.RemoveAt(bytes.GetSize() - 1);
        bytes.PushBack('\0');
        record = CMyString(&bytes[0]);
        return true;
    }

    int FindIndex(const CMyString& movieId) const
    {
        for (int i = 0; i < m_Prices.GetSize(); ++i)
            if (m_Prices[i].movieId == movieId)
                return i;
        return -1;
    }

    CMyArray<TicketPrice> m_Prices;
};

template <typename T>
void PrintRecords(const CMyArray<T*>& records)
{
    if (records.IsEmpty())
        std::cout << "No results found.\n";

    for (int i = 0; i < records.GetSize(); ++i)
    {
        if (i > 0)
            std::cout << "------------------------------------------------------------\n";
        records[i]->PrintInfo();
    }
}

void AddMovie(CCinema& cinema)
{
    const int kind = ReadInt("Format (1. 2D, 2. 3D): ", 1, 2);
    const CMyString id = ReadText("Movie ID: ");
    const CMyString title = ReadText("Movie title: ", true);
    std::unique_ptr<CMovie> movie;
    if (kind == 1)
        movie.reset(new C2DMovie(id, title));
    else
    {
        const double fee = ReadPrice("3D glasses surcharge (VND): ");
        const CMyString sound = ReadText("Audio format: ");
        movie.reset(new C3DMovie(id, title, fee, sound));
    }
    if (!std::cin)
        return;
    if (cinema.AddMovie(movie.get()))
    {
        movie.release();
        std::cout << "Movie added.\n";
    }
    else
        std::cout << "This movie ID already exists.\n";
}

void MovieMenu(CCinema& cinema, TicketPrices& prices)
{
    while (std::cin)
    {
        const char* const actions[] = {
            "List movies", "Add a 2D or 3D movie",
            "Edit a movie title", "Delete a movie",
            "Search by title"
        };
        switch (SelectAction("MOVIE MANAGEMENT", actions))
        {
        case 0: return;
        case 1: PrintRecords(cinema.GetMovies()); break;
        case 2: AddMovie(cinema); break;
        case 3:
        {
            const CMyString id = ReadText("Movie ID: ");
            const CMyString title = ReadText("New title: ", true);
            if (std::cin)
                std::cout << (cinema.EditMovieTitle(id, title) ? "Movie title updated.\n"
                    : "Movie ID not found or the title is already the same.\n");
            break;
        }
        case 4:
        {
            const CMyString id = ReadText("Movie ID: ");
            if (std::cin)
            {
                if (cinema.RemoveMovie(id))
                {
                    prices.RemoveMovie(id);
                    std::cout << "Movie deleted.\n";
                }
                else
                    std::cout << "Movie ID not found or the movie has scheduled showtimes.\n";
            }
            break;
        }
        case 5:
        {
            const CMyString name = ReadLine("Enter part of a movie title (press Enter to list all movies): ");
            if (std::cin)
                PrintRecords(cinema.FindMoviesByTitle(name));
            break;
        }
        }
    }
}

void ListRooms(const CCinema& cinema)
{
    const auto& rooms = cinema.GetRooms();
    if (rooms.IsEmpty())
        std::cout << "No screening rooms yet.\n";
    for (int i = 0; i < rooms.GetSize(); ++i)
    {
        const auto size = rooms[i]->GetRoom();
        std::cout << "  " << rooms[i]->GetId() << " | " << size.first
                  << " rows x " << size.second << " columns\n";
    }
}

void AddRoom(CCinema& cinema)
{
    const CMyString id = ReadText("Room ID: ");
    if (!std::cin)
        return;
    if (FindById(cinema.GetRooms(), id))
    {
        std::cout << "This room ID already exists.\n";
        return;
    }

    const int rows = ReadInt("Number of rows: ", 1, INT_MAX);
    const int cols = ReadInt("Number of columns: ", 1, INT_MAX);
    if (!std::cin)
        return;
    std::unique_ptr<CRoom> room(new CRoom(rows, cols));
    if (room->SetId(id) && cinema.AddRoom(room.get()))
    {
        room.release();
        std::cout << "Room added.\n";
    }
}

void ConfigureSeat(const CCinema& cinema)
{
    ListRooms(cinema);
    if (cinema.GetRooms().IsEmpty())
        return;
    CRoom* room = FindById(cinema.GetRooms(), ReadText("Room ID: "));
    if (!room)
    {
        if (std::cin)
            std::cout << "Room not found.\n";
        return;
    }

    const auto size = room->GetRoom();
    const int row = ReadInt("Seat row: ", 1, size.first) - 1;
    const int col = ReadInt("Seat column: ", 1, size.second) - 1;
    std::cout << "Current seat type: " << SeatLabel(room->GetSeat(row, col).GetSeatType())
              << "\n  1. Standard    2. VIP    3. Couple seat\n";
    const SeatType kinds[] = { SeatType::Standard, SeatType::VIP, SeatType::Couple };
    const int choice = ReadInt("New seat type: ", 1, 3);
    if (std::cin && room->SetSeatType(row, col, kinds[choice - 1]))
        std::cout << "Seat type updated.\n";
}

void RoomMenu(CCinema& cinema)
{
    while (std::cin)
    {
        const char* const actions[] = {
            "List rooms", "Add a room",
            "Change a seat type"
        };
        switch (SelectAction("SCREENING ROOMS", actions))
        {
        case 0: return;
        case 1: ListRooms(cinema); break;
        case 2: AddRoom(cinema); break;
        case 3: ConfigureSeat(cinema); break;
        }
    }
}

void PrintShowtime(const CShowTime& show)
{
    std::cout << "  " << show.GetId() << " | " << show.GetStartTime() << " | "
              << show.GetMovie()->GetTitle() << " | Room " << show.GetShowRoom()->GetId() << '\n';
}

void ListShowtimes(const CCinema& cinema)
{
    const auto& shows = cinema.GetShowtimes();
    if (shows.IsEmpty())
        std::cout << "No showtimes yet.\n";
    for (int i = 0; i < shows.GetSize(); ++i)
        PrintShowtime(*shows[i]);
}

CShowTime* SelectShowtime(CCinema& cinema)
{
    ListShowtimes(cinema);
    if (cinema.GetShowtimes().IsEmpty())
        return nullptr;
    CShowTime* show = cinema.FindShowtime(ReadText("Showtime ID: "));
    if (std::cin && !show)
        std::cout << "Showtime not found.\n";
    return show;
}

void DisplaySeats(const CShowTime& show)
{
    PrintShowtime(show);
    std::cout << "  [O] Available   [V] Available VIP   [X] Booked\n";
    const auto size = show.GetShowRoom()->GetRoom();
    const int columnDigits = NumberText(size.second).Length();
    const int seatWidth = columnDigits > 2 ? columnDigits + 1 : 3;
    const int seatMapWidth = size.second * seatWidth;
    const int rowLabelWidth = NumberText(size.first).Length() + 2;
    const char screen[] = "=== SCREEN ===";
    const int screenWidth = sizeof(screen) - 1;
    const int padding = seatMapWidth > screenWidth ? (seatMapWidth - screenWidth) / 2 : 0;
    std::cout << std::setw(rowLabelWidth + padding + screenWidth) << screen << '\n';
    show.DisplaySeats();
}

void CreateShowtime(CCinema& cinema)
{
    if (cinema.GetMovies().IsEmpty() || cinema.GetRooms().IsEmpty())
    {
        std::cout << "Add a movie and a room before scheduling a showtime.\n";
        return;
    }

    PrintRecords(cinema.GetMovies());
    const CMyString movie = ReadText("Movie ID: ");
    ListRooms(cinema);
    const CMyString room = ReadText("Room ID: ");
    const CMyString show = ReadText("New showtime ID: ");
    const CMyString start = ReadTime("Start time (YYYY-MM-DD HH:MM): ");
    if (std::cin)
        std::cout << (cinema.Schedule(movie, room, show, start) ? "Showtime scheduled.\n"
            : "Could not schedule the showtime. Check the movie ID, room ID, showtime ID, and room availability at the selected time.\n");
}

void ShowtimeMenu(CCinema& cinema)
{
    while (std::cin)
    {
        const char* const actions[] = {
            "List showtimes", "Schedule a showtime",
            "View the seat map"
        };
        switch (SelectAction("SHOWTIMES", actions))
        {
        case 0: return;
        case 1: ListShowtimes(cinema); break;
        case 2: CreateShowtime(cinema); break;
        case 3:
            if (const CShowTime* show = SelectShowtime(cinema))
                DisplaySeats(*show);
            break;
        }
    }
}

void AddCustomer(CCinema& cinema)
{
    const CMyString id = ReadText("Customer ID: ");
    const CMyString name = ReadText("Full name: ", true);
    const CMyString phone = ReadText("Phone number: ");
    const CardTier tier = ReadCardTier();
    if (!std::cin)
        return;

    std::unique_ptr<CCustomer> customer(new CCustomer());
    // Initialize the customer ID through the existing record loader.
    const CMyString record = CMyString("CUSTOMER,") + id + ",\"" + name + "\"," +
        phone + ",0," + CardLabel(tier);
    if (customer->FromFileString(record) && cinema.AddCustomer(customer.get()))
    {
        customer.release();
        std::cout << "Customer added.\n";
    }
    else
        std::cout << "The customer ID already exists or the details are invalid.\n";
}

void CustomerMenu(CCinema& cinema)
{
    while (std::cin)
    {
        const char* const actions[] = {
            "List customers", "Add a customer",
            "Change a card tier", "Add loyalty points"
        };
        const int choice = SelectAction("CUSTOMERS", actions);
        switch (choice)
        {
        case 0: return;
        case 1: PrintRecords(cinema.GetCustomers()); break;
        case 2: AddCustomer(cinema); break;
        case 3:
        case 4:
        {
            const auto& customers = cinema.GetCustomers();
            if (customers.IsEmpty())
            {
                std::cout << "No customers found. Add a customer first.\n";
                break;
            }

            PrintRecords(customers);
            std::cout << '\n';
            CCustomer* customer = FindById(customers, ReadText("Customer ID: "));
            if (!std::cin)
                return;
            if (!customer)
                std::cout << "Customer not found.\n";
            else if (choice == 4)
            {
                const int points = ReadInt("Points to add: ", 1, INT_MAX);
                if (std::cin)
                    std::cout << (customer->AddPoints(points) ? "Loyalty points added.\n"
                        : "The new points total exceeds the supported limit.\n");
            }
            else
            {
                const CardTier tier = ReadCardTier();
                if (std::cin)
                    std::cout << (customer->UpdateCardTier(tier) ? "Card tier updated.\n"
                        : "The customer already has this card tier.\n");
            }
            break;
        }
        }
    }
}

void PrintTicketPrices(const CMovie& movie, const TicketPrice& price)
{
    std::cout << "\nTicket prices for " << movie.GetTitle() << '\n'
              << std::fixed << std::setprecision(2);
    for (const TicketKind kind : ticketKinds)
        std::cout << "  " << TicketLabel(kind) << ": " << price.Total(kind) << " VND\n";
    std::cout << std::defaultfloat << std::setprecision(6);
}

void TicketSalesMenu(const CCinema& cinema, TicketPrices& prices)
{
    while (std::cin)
    {
        const char* const actions[] = {
            "Set the Standard ticket price", "View ticket prices", "Set the VIP surcharge"
        };
        const int choice = SelectAction("CINEMA | TICKET SALES", actions);
        if (choice == 0)
            return;

        PrintRecords(cinema.GetMovies());
        if (cinema.GetMovies().IsEmpty())
            continue;
        const CMyString id = ReadText("Movie ID: ");
        if (!std::cin)
            return;
        const CMovie* movie = FindById(cinema.GetMovies(), id);
        if (!movie)
        {
            std::cout << "Movie not found.\n";
            continue;
        }

        const TicketPrice* current = prices.Find(id);
        if (choice == 1 || (choice == 3 && current))
        {
            TicketPrice price = current ? *current : TicketPrice{ id, 0.0, 0.0 };
            if (choice == 1)
                price.base = ReadPrice("Standard ticket price (VND): ");
            else
                price.vipFee = ReadPrice("VIP surcharge (VND, enter 0 for no surcharge): ");
            if (!std::cin)
                return;

            if (!IsPrice(price.Total(TicketKind::VIP)))
            {
                std::cout << "The VIP ticket price is out of range.\n";
                continue;
            }
            prices.Set(price);
            std::cout << (choice == 1 ? "Standard ticket price updated.\n" : "VIP surcharge updated.\n");
        }

        if (const TicketPrice* price = prices.Find(id))
            PrintTicketPrices(*movie, *price);
        else
            std::cout << "Set the Standard ticket price for this movie first.\n";
    }
}

void BuyTicket(CCinema& cinema, const TicketPrices& prices)
{
    Heading("CUSTOMER | BUY A TICKET");
    const CShowTime* show = SelectShowtime(cinema);
    if (!show)
        return;

    const CMovie& movie = *show->GetMovie();
    const TicketPrice* price = prices.Find(movie.GetId());
    if (!price)
    {
        std::cout << "The cinema has not published prices for this movie yet.\n";
        return;
    }

    PrintTicketPrices(movie, *price);
    const TicketKind kind = ReadTicketKind();
    if (!std::cin)
        return;

    DisplaySeats(*show);
    const CRoom& room = *show->GetShowRoom();
    const auto size = room.GetRoom();
    const int row = ReadInt("Seat row: ", 1, size.first) - 1;
    const int col = ReadInt("Seat column: ", 1, size.second) - 1;
    if (!std::cin)
        return;
    if (room.GetSeat(row, col).IsVIP() != (kind == TicketKind::VIP))
    {
        std::cout << "VIP seats require a VIP ticket. Standard and couple seats use Standard or Student tickets.\n";
        return;
    }

    CBookingService booking(&cinema);
    const double vipFee = kind == TicketKind::VIP ? price->vipFee : 0.0;
    if (booking.SellTicket(show->GetId(), row, col, kind, price->base, vipFee, CurrentTime()))
        std::cout << "Ticket purchased.\n";
    else if (std::cin)
        std::cout << "Purchase was not completed. Check seat availability and payment confirmation.\n";
}

void ReportMenu(const CCinema& cinema)
{
    const CRevenueReport report(cinema);
    while (std::cin)
    {
        const char* const actions[] = {
            "By movie", "By ticket type",
            "By sale date and time", "List sold tickets"
        };
        double revenue = 0;
        switch (SelectAction("REVENUE REPORTS", actions))
        {
        case 0: return;
        case 1:
            PrintRecords(cinema.GetMovies());
            revenue = report.ByMovie(ReadText("Movie ID: "));
            break;
        case 2:
            revenue = report.ByTicketKind(ReadTicketKind());
            break;
        case 3:
        {
            const CMyString from = ReadTime("From (YYYY-MM-DD HH:MM): ");
            const CMyString to = ReadTime("Until, exclusive (YYYY-MM-DD HH:MM): ");
            if (!(from < to))
            {
                if (std::cin)
                    std::cout << "The end time must be after the start time.\n";
                continue;
            }
            revenue = report.BySaleTime(from, to);
            break;
        }
        case 4:
            PrintRecords(cinema.GetSoldTickets());
            continue;
        }
        if (std::cin)
            std::cout << "Revenue: " << std::fixed << std::setprecision(2) << revenue
                      << std::defaultfloat << std::setprecision(6) << " VND\n";
    }
}

const char* const dataDirectory = "data";
const char* const saveTempPrefix = ".cinecore-save-";

CMyString DataPath(const CMyString& name)
{
    return CMyString(dataDirectory) + "/" + name;
}

bool EnsureDataDirectory()
{
#ifdef _WIN32
    if (CreateDirectoryA(dataDirectory, nullptr))
        return true;
    const DWORD attributes = GetFileAttributesA(dataDirectory);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY);
#else
    if (mkdir(dataDirectory, 0777) == 0)
        return true;
    struct stat info{};
    return stat(dataDirectory, &info) == 0 && S_ISDIR(info.st_mode);
#endif
}

bool IsDataFileName(const CMyString& name)
{
    if (name.Length() == 0 || name[name.Length() - 1] == '.' || name.Find(saveTempPrefix) == 0)
        return false;
    for (int i = 0; i < name.Length(); ++i)
    {
        const unsigned char ch = name[i];
        if (ch < ' ' || std::strchr("<>:\"/\\|?*", ch))
            return false;
    }
    return true;
}

bool ListDataFiles(CMyArray<CMyString>& names)
{
#ifdef _WIN32
    const CMyString pattern = DataPath("*");
    WIN32_FIND_DATAA entry{};
    const HANDLE search = FindFirstFileA(&pattern[0], &entry);
    if (search == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND;

    try
    {
        do
        {
            if ((entry.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) == 0)
            {
                const CMyString name(entry.cFileName);
                if (IsDataFileName(name))
                    names.PushBack(name);
            }
        } while (FindNextFileA(search, &entry));
    }
    catch (...)
    {
        FindClose(search);
        throw;
    }
    const bool complete = GetLastError() == ERROR_NO_MORE_FILES;
    FindClose(search);
#else
    DIR* directory = opendir(dataDirectory);
    if (!directory)
        return false;

    bool complete;
    try
    {
        for (;;)
        {
            errno = 0;
            const dirent* entry = readdir(directory);
            if (!entry)
            {
                complete = errno == 0;
                break;
            }
            const CMyString name(entry->d_name);
            if (!IsDataFileName(name))
                continue;

            const CMyString path = DataPath(name);
            struct stat info{};
            if (lstat(&path[0], &info) == 0 && S_ISREG(info.st_mode))
                names.PushBack(name);
        }
    }
    catch (...)
    {
        closedir(directory);
        throw;
    }
    closedir(directory);
#endif
    return complete;
}

CMyString SelectDataFile()
{
    CMyArray<CMyString> names;
    if (!ListDataFiles(names))
    {
        std::cout << "Could not list files in data/.\n";
        return CMyString();
    }
    if (names.IsEmpty())
    {
        std::cout << "No saved files in data/.\n";
        return CMyString();
    }

    names.Sort();
    std::cout << "Files in data/:\n";
    for (int i = 0; i < names.GetSize(); ++i)
        std::cout << "  " << names[i] << '\n';

    while (std::cin)
    {
        const CMyString name = ReadLine("File name (press Enter to go back): ");
        if (!std::cin || name.Length() == 0)
            break;

        for (int i = 0; i < names.GetSize(); ++i)
            if (names[i] == name)
                return name;

        std::cout << "Enter a file name from the list.\n";
    }
    return CMyString();
}

CMyString ReserveSavePath()
{
#ifdef _WIN32
    static int attempt = 0;
    CMyString prefix = DataPath(saveTempPrefix) + NumberText(static_cast<int>(GetCurrentProcessId())) + ".";
    while (attempt < INT_MAX)
    {
        CMyString tempPath = prefix + NumberText(++attempt);
        const HANDLE file = CreateFileA(&tempPath[0], GENERIC_WRITE, 0, nullptr,
                                        CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file != INVALID_HANDLE_VALUE)
        {
            CloseHandle(file);
            return tempPath;
        }
        const DWORD error = GetLastError();
        if (error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS)
            break;
    }
#else
    CMyString tempPath = DataPath(saveTempPrefix) + "XXXXXX";
    const int file = mkstemp(&tempPath[0]);
    if (file >= 0)
    {
        close(file);
        return tempPath;
    }
#endif
    return CMyString();
}

bool SaveCinema(const CMyString& path, const CCinema& cinema, const TicketPrices& prices)
{
    const CMyString tempPath = ReserveSavePath();
    if (tempPath.Length() == 0)
        return false;

    try
    {
        const CCinemaFileStore store(tempPath);
        if (store.Save(cinema) && prices.Save(tempPath))
        {
#ifdef _WIN32
            if (MoveFileExA(&tempPath[0], &path[0], MOVEFILE_REPLACE_EXISTING))
#else
            if (std::rename(&tempPath[0], &path[0]) == 0)
#endif
                return true;
        }
    }
    catch (...)
    {
        std::remove(&tempPath[0]);
        throw;
    }
    std::remove(&tempPath[0]);
    return false;
}

void FileMenu(std::unique_ptr<CCinema>& cinema, std::unique_ptr<TicketPrices>& prices)
{
    while (std::cin)
    {
        const char* const actions[] = {
            "Save to a file", "Open a saved file"
        };
        const int choice = SelectAction("DATA FILES", actions);
        if (choice == 0)
            return;

        if (!EnsureDataDirectory())
        {
            std::cout << "Could not open or create the data/ folder.\n";
            continue;
        }

        if (choice == 1)
        {
            CMyString name = ReadLine("File name in data/ (press Enter to use cinecore.txt): ");
            if (!std::cin)
                return;
            if (name.Length() == 0)
                name = "cinecore.txt";
            if (!IsDataFileName(name))
            {
                std::cout << "Enter a valid file name without a folder path.\n";
                continue;
            }

            const CMyString path = DataPath(name);
            if (SaveCinema(path, *cinema, *prices))
                std::cout << "Data saved to " << path << ".\n";
            else
                std::cout << "Could not save the data.\n";
        }
        else
        {
            const CMyString name = SelectDataFile();
            if (name.Length() == 0)
                continue;

            const CMyString answer = ReadLine(
                "Loading this file will replace all data in the current session. Continue (y/n): ");
            if (!std::cin)
                return;
            if (answer.ToLower() != "y")
            {
                std::cout << "Load canceled.\n";
                continue;
            }

            const CMyString path = DataPath(name);
            const CCinemaFileStore store(path);
            std::unique_ptr<CCinema> loaded(new CCinema());
            std::unique_ptr<TicketPrices> loadedPrices(new TicketPrices());
            if (store.Load(*loaded) && loadedPrices->Load(path, *loaded))
            {
                cinema.swap(loaded);
                prices.swap(loadedPrices);
                std::cout << "Data loaded.\n";
            }
            else
                std::cout << "Could not open the file or the file contains invalid data.\n";
        }
    }
}
}

int RunCinemaConsole()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    ClearScreen();
    std::unique_ptr<CCinema> cinema(new CCinema());
    std::unique_ptr<TicketPrices> prices(new TicketPrices());
    while (std::cin)
    {
        Heading("CINECORE  |  CINEMA MANAGEMENT");
        std::cout << "  1. Movies\n"
                  << "  2. Screening rooms\n"
                  << "  3. Showtimes and seat maps\n"
                  << "  4. Customers\n"
                  << "  5. Sell tickets (cinema pricing)\n"
                  << "  6. Buy a ticket (customer)\n"
                  << "  7. Revenue reports\n"
                  << "  8. Save or open data\n"
                  << "  0. Exit\n";
        try
        {
            switch (ReadMenuChoice(8))
            {
            case 0: std::cout << "CineCore closed.\n"; return 0;
            case 1: MovieMenu(*cinema, *prices); break;
            case 2: RoomMenu(*cinema); break;
            case 3: ShowtimeMenu(*cinema); break;
            case 4: CustomerMenu(*cinema); break;
            case 5: TicketSalesMenu(*cinema, *prices); break;
            case 6: BuyTicket(*cinema, *prices); break;
            case 7: ReportMenu(*cinema); break;
            case 8: FileMenu(cinema, prices); break;
            }
        }
        catch (const std::exception& error)
        {
            std::cout << "Operation failed. " << error.what() << '\n';
        }
    }
    return 0;
}

