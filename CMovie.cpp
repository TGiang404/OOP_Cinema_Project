#include "CMovie.h"
#include "CFileOutput.h"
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
CMyString CMovie::GetId() const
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
    if (!HasText(m_Id))
        return CMyString();
    return CMyString("MOVIE,") + m_Id + ",2D,\"" + m_Title + "\"";
}

bool CMovie::FromFileString(const CMyString& line)
{
    Fields fields;
    if (!SplitCsvFields(line, fields) || fields.GetSize() != 4 ||
        fields[0] != "MOVIE" || fields[2] != "2D" || !HasText(fields[1]))
        return false;
    m_Id = fields[1];
    m_Title = fields[3];
    return true;
}
