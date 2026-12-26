#include "CMovie.h"

CMovie::CMovie() : m_Id(""), m_Title("")
{
}

CMovie::CMovie(CMyString Id, CMyString title) : m_Id(Id), m_Title(title)
{
}

CMyString CMovie::GetTitle() const
{
	return m_Title;
}
CMyString CMovie::GetTitle() const
{
	return m_Id;
}

bool CMovie::SetTitle(const CMyString& title)
{
	if (m_Title != title) {
		m_Title = title;
		return true;
	}
	return false;
}

void CMovie::PrintInfo() const
{
	cout << "Movie ID: " << m_Id << '\n'
		<< "Title: " << m_Title << '\n';
}

CMyString CMovie::ToFileString() const
{
	return CMyString();
}

bool CMovie::FromFileString(const CMyString& line)
{
	return false;
}
