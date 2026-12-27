#include "CCustomer.h"
#include <limits>

CCustomer::CCustomer() : m_Id(""), m_LoyaltyPoints(0), m_CardTier(CardTier::Standard)
{
}

CCustomer::~CCustomer()
{
}

bool CCustomer::AddPoints(int points)
{
    if (points > 0 && points <= std::numeric_limits<int>::max() - m_LoyaltyPoints) {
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

CMyString CCustomer::GetId() const
{
    return m_Id;
}

CMyString CCustomer::ToFileString() const
{
    const char* tier = CardLabel(m_CardTier);
    if (!HasText(m_Id) || m_LoyaltyPoints < 0 || !tier)
        return CMyString();
    return CMyString("CUSTOMER,") + m_Id + ",\"" + m_FullName + "\"," +
        m_Phone + "," + NumberText(m_LoyaltyPoints) + "," + tier;
}

bool CCustomer::FromFileString(const CMyString& line)
{
    Fields fields;
    int points;
    CardTier tier;
    if (!SplitCsvFields(line, fields) || fields.GetSize() != 6 ||
        fields[0] != "CUSTOMER" || !HasText(fields[1]) ||
        !ReadNumber(fields[4], points) || points < 0 ||
        !ReadCardTier(fields[5], tier))
        return false;
    m_Id = fields[1];
    m_FullName = fields[2];
    m_Phone = fields[3];
    m_LoyaltyPoints = points;
    m_CardTier = tier;
    return true;
}