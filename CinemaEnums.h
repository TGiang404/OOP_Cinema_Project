#pragma once

#include "CMyString.h"

enum class SeatType
{
    Standard,
    VIP,
    Couple
};

enum class CardTier
{
    Standard,
    Silver,
    Gold
};

enum class Shift
{
    None,
    Morning,
    Afternoon,
    Evening
};

enum class TicketKind
{
    Standard,
    VIP,
    Student
};

inline const char* SeatLabel(SeatType type)
{
    switch (type)
    {
    case SeatType::Standard: return "Standard";
    case SeatType::VIP: return "VIP";
    case SeatType::Couple: return "Couple";
    }
    return nullptr;
}

inline const char* CardLabel(CardTier tier)
{
    switch (tier)
    {
    case CardTier::Standard: return "Standard";
    case CardTier::Silver: return "Silver";
    case CardTier::Gold: return "Gold";
    }
    return nullptr;
}

inline const char* ShiftLabel(Shift shift)
{
    switch (shift)
    {
    case Shift::None: return "None";
    case Shift::Morning: return "Morning";
    case Shift::Afternoon: return "Afternoon";
    case Shift::Evening: return "Evening";
    }
    return nullptr;
}

inline const char* TicketLabel(TicketKind kind)
{
    switch (kind)
    {
    case TicketKind::Standard: return "Standard";
    case TicketKind::VIP: return "VIP";
    case TicketKind::Student: return "Student";
    }
    return nullptr;
}

inline bool ReadSeatType(const CMyString& label, SeatType& type)
{
    if (label == "Standard") type = SeatType::Standard;
    else if (label == "VIP") type = SeatType::VIP;
    else if (label == "Couple") type = SeatType::Couple;
    else return false;
    return true;
}

inline bool ReadCardTier(const CMyString& label, CardTier& tier)
{
    if (label == "Standard") tier = CardTier::Standard;
    else if (label == "Silver") tier = CardTier::Silver;
    else if (label == "Gold") tier = CardTier::Gold;
    else return false;
    return true;
}
