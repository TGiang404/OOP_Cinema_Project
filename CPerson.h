#pragma once
#include "CMyString.h"

class CPerson
{
public:
	CPerson();
	bool SetFullName(const CMyString& name);
	bool SetPhone(const CMyString& phone);
	virtual ~CPerson() = default;

protected:
	CMyString m_FullName;
	CMyString m_Phone;
};

