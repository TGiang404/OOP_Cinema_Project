#include "CSeat.h"

CSeat::CSeat() : m_SeatType(SeatType::Standard)
{
}

CSeat::~CSeat()
{
}

SeatType CSeat::GetSeatType() const
{
    return m_SeatType;
}

void CSeat::SetSeatType(SeatType type)
{
    m_SeatType = type;
}

bool CSeat::IsVIP() const
{
    if (m_SeatType == SeatType::VIP) {
        return true;
    }
    return false;
}
