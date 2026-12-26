#pragma once
#include "CMyString.h"
class ISerializable
{
public:
	virtual ~ISerializable() = default;
	virtual CMyString ToFileString() const = 0;
	virtual bool FromFileString(const CMyString& line) = 0;
};

