#pragma once

class IPrintable
{
public:
	virtual ~IPrintable() = default;
	virtual void PrintInfo() const = 0;
};

