#pragma once
#include <iostream>
#include "CMyArray.h"
using namespace std;
class CMyString
{
public:
	CMyString();
	CMyString(const char* input);
	CMyString(const CMyString& other);
	~CMyString();
	CMyString& operator=(const CMyString& other);
	CMyString operator+(const CMyString& other);
	CMyString& operator+=(const CMyString& other);
	char& operator[](int index);
	char& operator[](int index) const;
	bool operator==(const CMyString& other) const;
	bool operator!=(const CMyString& other) const;
	bool operator<(const CMyString& other) const;
	bool operator>(const CMyString& other) const;
	friend ostream& operator<<(ostream& os, const CMyString& str);
	friend istream& operator>>(istream& is, CMyString& str);

	int Length() const;
	CMyString SubString(int start, int count) const;
	CMyString ToUpper() const;
	CMyString ToLower() const;
	CMyString Trim() const;
	int Find(const CMyString& substring) const;
	CMyArray<CMyString> Split(const char& delimiter) const;

private:
	char* m_pData;
	int m_nLength;
};

bool HasText(const CMyString& text);
bool IsPrice(double price);