#include "CStaff.h"

CStaff::CStaff() : m_StaffId(""), m_Shift(Shift::None)
{
}

CStaff::CStaff(CMyString Id, Shift shift) : m_StaffId(Id), m_Shift(shift)
{
}

CStaff::~CStaff()
{
}

bool CStaff::SetId(const CMyString& Id)
{
    if (Id.Length() > 0) {
        m_StaffId = Id;
    }
    return false;
}

Shift CStaff::GetShift() const
{
    return m_Shift;
}


bool CStaff::SetShift(Shift shift)
{
    if (m_Shift != shift) {
        m_Shift = shift;
        return true;
    }
    return false;
}
