#include "CPerson.h"

CPerson::CPerson() : m_FullName(""), m_Phone("")
{
}

bool CPerson::SetFullName(const CMyString& name)
{
    if (name.Length() > 0) {
        m_FullName = name;
        return true;
    }
    return false;
}

bool CPerson::SetPhone(const CMyString& phone)
{
    if (phone.Length() > 0) {
        m_Phone = phone;
        return true;
    }
    return false;
}
