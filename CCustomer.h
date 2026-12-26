#pragma once
#include "CPerson.h"
#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"
enum class CardTier
{
	Standard,
	Silver,
	Gold
};

class CCustomer : public CPerson, public IPrintable, public ISerializable
{
public:
	CCustomer();
	~CCustomer() override;
	bool AddPoints(int points);
	bool UpdateCardTier(CardTier cardTier);
	void PrintInfo() const;
	CMyString ToFileString() const;
	bool FromFileString(const CMyString& line);
private:
	CMyString m_Id;
	int  m_LoyaltyPoints;
	CardTier m_CardTier;
};

