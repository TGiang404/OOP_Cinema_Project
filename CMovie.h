#pragma once
#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"
#include "CFileOutput.h"

class CMovie : public IPrintable, public ISerializable
{
public:
	CMovie();
	CMovie(CMyString Id, CMyString title);
	virtual ~CMovie() = default;
	CMyString GetTitle() const;
	CMyString GetId() const;
	bool SetTitle(const CMyString& title);
	virtual void PrintInfo() const;
	virtual CMyString ToFileString() const;
	virtual bool FromFileString(const CMyString& line);

protected:
	CMyString m_Id;
	CMyString m_Title;

};
