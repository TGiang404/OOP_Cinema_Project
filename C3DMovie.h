#pragma once
#include "CMovie.h"

class C3DMovie : public CMovie
{
public:
	C3DMovie();
	C3DMovie(CMyString Id, CMyString title, double glFee, CMyString sFormat);

	~C3DMovie();

	bool SetGlassesFee(double fee);
	bool SetSoundFormat(const CMyString& format);
	void PrintInfo() const override;
	CMyString ToFileString() const override;
	bool FromFileString(const CMyString& line) override;

private:
	double m_GlassesFee;
	CMyString m_SoundFormat;
};

