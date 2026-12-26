#include "CCustomer.h"

CCustomer::CCustomer() : m_Id(""), m_LoyaltyPoints(0), m_CardTier(CardTier::Standard)
{
}

CCustomer::~CCustomer()
{
}

bool CCustomer::AddPoints(int points)
{
    if (points > 0) {
        m_LoyaltyPoints += points;
        return true;
    }
    return false;
}

bool CCustomer::UpdateCardTier(CardTier cardTier)
{
    if (m_CardTier != cardTier) {
        m_CardTier = cardTier;
        return true;
    }
    return false;
}

void CCustomer::PrintInfo() const
{
    const char* cardName = "Undefine";

    switch (m_CardTier)
    {
    case CardTier::Standard:
        cardName = "Standard";
        break;
    case CardTier::Silver:
        cardName = "Silver";
        break;
    case CardTier::Gold:
        cardName = "Gold";
        break;
    }

    std::cout << "Customer ID: " << m_Id << '\n'
        << "Name: " << m_FullName << '\n'
        << "Phone number: " << m_Phone << '\n'
        << "Loyalty points : " << m_LoyaltyPoints << '\n'
        << "Card tier: " << cardName << '\n';
}