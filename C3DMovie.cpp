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
    return CMyString();
}

bool C3DMovie::FromFileString(const CMyString& line)
{
    return false;
}
