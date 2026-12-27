#pragma once

#include "CMyString.h"

class CCinema;

class CCinemaFileStore
{
public:
    CCinemaFileStore(const CMyString& path);

    bool Save(const CCinema& cinema) const;

    bool Load(CCinema& cinema) const;

private:
    CMyString m_Path;
};
