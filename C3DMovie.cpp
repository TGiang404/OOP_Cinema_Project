#include "C3DMovie.h"

C3DMovie::C3DMovie() : CMovie(), m_GlassesFee(0), m_SoundFormat("")
{
}

C3DMovie::C3DMovie(CMyString Id, CMyString title, double glFee, CMyString sFormat)
    : CMovie(Id, title), m_SoundFormat(sFormat)
{
    if (glFee >= 0) {
        m_GlassesFee = glFee;
    }
}

C3DMovie::~C3DMovie()
{
}

bool C3DMovie::SetGlassesFee(double fee)
{
    if (fee >= 0) {
        m_GlassesFee = fee;
        return true;
    }
    return false;
}

bool C3DMovie::SetSoundFormat(const CMyString& format)
{
    if (format.Length() > 0) {
        m_SoundFormat = format;
        return true;
    }
    return false;
}

void C3DMovie::PrintInfo() const
{
    CMovie::PrintInfo();

    std::cout << "Movie type: 3D\n"
        << "Glasses fee: " << m_GlassesFee << '\n'
        << "Sound format: " << m_SoundFormat << '\n';
}

CMyString C3DMovie::ToFileString() const
{
    if (!HasText(m_Id) || !IsPrice(m_GlassesFee))
        return CMyString();
    return CMyString("MOVIE,") + m_Id + ",3D,\"" + m_Title + "\"," +
        NumberText(m_GlassesFee) + "," + m_SoundFormat;
}

bool C3DMovie::FromFileString(const CMyString& line)
{
    Fields fields;
    double fee;
    if (!SplitCsvFields(line, fields) || fields.GetSize() != 6 ||
        fields[0] != "MOVIE" || fields[2] != "3D" || !HasText(fields[1]) ||
        !ReadNumber(fields[4], fee) || !IsPrice(fee))
        return false;
    m_Id = fields[1];
    m_Title = fields[3];
    m_GlassesFee = fee;
    m_SoundFormat = fields[5];
    return true;
}
