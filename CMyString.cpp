#include "CMyString.h"
#include <cmath>

bool HasText(const CMyString& text)
{
    return text.Trim().Length() != 0;
}

bool IsPrice(double price)
{
    return std::isfinite(price) && price >= 0.0;
}

CMyString::CMyString()
{
	m_nLength = 0;
	m_pData = new char[1];
	m_pData[0] = '\0';
}

CMyString::CMyString(const char *input)
{
	if (input == nullptr)
	{
		m_nLength = 0;
		m_pData = new char[1];
		m_pData[0] = '\0';
	}
	else
	{
		m_nLength = 0;
		while (input[m_nLength] != 0)
		{
			m_nLength++;
		}
		m_pData = new char[m_nLength + 1];
		for (int i = 0; i < m_nLength; i++)
		{
			m_pData[i] = input[i];
		}
		m_pData[m_nLength] = '\0';
	}
}

CMyString::CMyString(const CMyString &other)
{
	m_nLength = other.m_nLength;
	m_pData = new char[m_nLength + 1];
	for (int i = 0; i < m_nLength; i++)
	{
		m_pData[i] = other.m_pData[i];
	}
	m_pData[m_nLength] = '\0';
}

CMyString::~CMyString()
{
	delete[] m_pData;
	m_pData = nullptr;
}

char &CMyString::operator[](int index)
{
	if (index < 0 || index >= m_nLength)
	{
		throw out_of_range("Out of range");
	}

	return m_pData[index];
}

char &CMyString::operator[](int index) const
{
	if (index < 0 || index >= m_nLength)
	{
		throw out_of_range("Out of range");
	}

	return m_pData[index];
}

bool CMyString::operator==(const CMyString &other) const
{
	if (m_nLength != other.m_nLength)
	{
		return false;
	}

	for (int i = 0; i < m_nLength; i++)
	{
		if (m_pData[i] != other.m_pData[i])
		{
			return false;
		}
	}

	return true;
}

bool CMyString::operator!=(const CMyString &other) const
{
	return !(*this == other);
}

bool CMyString::operator<(const CMyString &other) const
{
	int i = 0;
	while (i < m_nLength && i < other.m_nLength)
	{
		if (m_pData[i] < other.m_pData[i])
		{
			return true;
		}
		if (m_pData[i] > other.m_pData[i])
		{
			return false;
		}
		i++;
	}

	return m_nLength < other.m_nLength;
}

bool CMyString::operator>(const CMyString &other) const
{
	return other < *this;
}

int CMyString::Length() const
{
	return m_nLength;
}

CMyString CMyString::SubString(int start, int count) const
{
	if (start < 0 || start >= m_nLength || count <= 0)
	{
		return CMyString();
	}

	if (start + count > m_nLength)
	{
		count = m_nLength - start;
	}

	char *temp = new char[count + 1];

	for (int i = 0; i < count; i++)
	{
		temp[i] = m_pData[start + i];
	}

	temp[count] = '\0';

	CMyString result(temp);

	delete[] temp;

	return result;
}

CMyString CMyString::ToUpper() const
{
	CMyString result(*this);

	for (int i = 0; i < result.m_nLength; i++)
	{
		if (result.m_pData[i] >= 'a' && result.m_pData[i] <= 'z')
		{
			result.m_pData[i] -= 32;
		}
	}

	return result;
}

CMyString CMyString::ToLower() const
{
	CMyString result(*this);

	for (int i = 0; i < result.m_nLength; i++)
	{
		if (result.m_pData[i] >= 'A' && result.m_pData[i] <= 'Z')
		{
			result.m_pData[i] += 32;
		}
	}

	return result;
}

CMyString CMyString::Trim() const
{
	int start = 0;
	int end = m_nLength - 1;
	while (start < m_nLength && m_pData[start] == ' ')
	{
		start++;
	}
	while (end >= start && m_pData[end] == ' ')
	{
		end--;
	}
	int newLength = end - start + 1;
	char *temp = new char[newLength + 1];
	for (int i = 0; i < newLength; i++)
	{
		temp[i] = m_pData[start + i];
	}
	temp[newLength] = '\0';
	CMyString result(temp);
	delete[] temp;
	return result;
}

int CMyString::Find(const CMyString &substring) const
{
	if (substring.m_nLength == 0)
	{
		return 0;
	}

	if (substring.m_nLength > m_nLength)
	{
		return -1;
	}

	for (int i = 0; i <= m_nLength - substring.m_nLength; i++)
	{
		bool found = true;

		for (int j = 0; j < substring.m_nLength; j++)
		{
			if (m_pData[i + j] != substring.m_pData[j])
			{
				found = false;
				break;
			}
		}

		if (found)
		{
			return i;
		}
	}

	return -1;
}

CMyArray<CMyString> CMyString::Split(const char &delimiter) const
{
	CMyArray<CMyString> result;

	int start = 0;

	for (int i = 0; i <= m_nLength; i++)
	{
		if (m_pData[i] == delimiter || m_pData[i] == '\0')
		{
			int count = i - start;

			char *temp = new char[count + 1];

			for (int j = 0; j < count; j++)
			{
				temp[j] = m_pData[start + j];
			}

			temp[count] = '\0';

			CMyString item(temp);

			result.PushBack(item);

			delete[] temp;

			start = i + 1;
		}
	}

	return result;
}

CMyString &CMyString::operator=(const CMyString &other)
{
	if (this == &other)
	{
		return *this;
	}

	char *newData = new char[other.m_nLength + 1];

	for (int i = 0; i < other.m_nLength; i++)
	{
		newData[i] = other.m_pData[i];
	}

	newData[other.m_nLength] = '\0';

	delete[] m_pData;
	m_pData = newData;
	m_nLength = other.m_nLength;

	return *this;
}

CMyString CMyString::operator+(const CMyString &other)
{
	int newLength = m_nLength + other.m_nLength;
	char *temp = new char[newLength + 1];
	for (int i = 0; i < m_nLength; i++)
	{
		temp[i] = m_pData[i];
	}
	for (int i = 0; i < other.m_nLength; i++)
	{
		temp[m_nLength + i] = other.m_pData[i];
	}
	temp[newLength] = '\0';
	CMyString result(temp);

	delete[] temp;

	return result;
}

CMyString &CMyString::operator+=(const CMyString &other)
{
	int oldLength = m_nLength;
	int newLength = m_nLength + other.m_nLength;

	char *temp = new char[newLength + 1];

	for (int i = 0; i < oldLength; i++)
	{
		temp[i] = m_pData[i];
	}

	for (int i = 0; i < other.m_nLength; i++)
	{
		temp[oldLength + i] = other.m_pData[i];
	}

	temp[newLength] = '\0';

	delete[] m_pData;

	m_pData = temp;
	m_nLength = newLength;

	return *this;
}

ostream &operator<<(ostream &os, const CMyString &str)
{
	os << str.m_pData;
	return os;
}

istream &operator>>(istream &is, CMyString &str)
{
	const int MAX_SIZE = 1000;

	char temp[MAX_SIZE];

	is.width(MAX_SIZE);

	if (is >> temp)
	{
		int length = 0;

		while (temp[length] != '\0')
		{
			length++;
		}

		char *newData = new char[length + 1];

		for (int i = 0; i < length; i++)
		{
			newData[i] = temp[i];
		}

		newData[length] = '\0';

		delete[] str.m_pData;

		str.m_pData = newData;
		str.m_nLength = length;
	}

	return is;
}
