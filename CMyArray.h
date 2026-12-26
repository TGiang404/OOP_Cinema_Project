#pragma once

template <typename T>
class CMyArray
{
public:
	CMyArray();
	CMyArray(int capacity);
	CMyArray(const CMyArray<T>& other);
	~CMyArray();
	CMyArray<T>& operator=(const CMyArray<T>& other);
	T& operator[](int index);
	const T& operator[](int index) const;
	CMyArray<T>& PushBack(const T& item);
	CMyArray<T>& InsertAt(int index, const T& item);
	CMyArray<T>& RemoveAt(int index);
	CMyArray<T>& Clear();
	int GetSize() const;
	bool IsEmpty() const;
	CMyArray<T>& Sort();
private:
	T* m_pItems;
	int m_nSize;
	int m_nCapacity;
};

#include "CMyArray.cpp"
