#ifndef CMYARRAY_CPP_INCLUDED
#define CMYARRAY_CPP_INCLUDED

#include "CMyArray.h"
#include <stdexcept>
template <typename T>
CMyArray<T>::CMyArray()
{
	m_pItems = nullptr;
	m_nCapacity = 0;
	m_nSize = 0;
}

template <typename T>
CMyArray<T>::CMyArray(int capacity)
{
	if (capacity <= 0)
	{
		m_pItems = nullptr;
		m_nCapacity = 0;
		m_nSize = 0;
	}
	else
	{
		m_nCapacity = capacity;
		m_pItems = new T[m_nCapacity];
		m_nSize = 0;
	}
}

template <typename T>
CMyArray<T>::CMyArray(const CMyArray<T> &other)
{
	m_pItems = nullptr;
	m_nSize = other.m_nSize;
	m_nCapacity = other.m_nCapacity;
	if (m_nCapacity > 0)
	{
		m_pItems = new T[m_nCapacity];
		for (int i = 0; i < other.m_nSize; i++)
		{
			m_pItems[i] = other.m_pItems[i];
		}
	}
}

template <typename T>
CMyArray<T>::~CMyArray()
{
	delete[] m_pItems;
	m_pItems = nullptr;
}

template <typename T>
CMyArray<T> &CMyArray<T>::operator=(const CMyArray<T> &other)
{
	if (this == &other)
	{
		return *this;
	}
	delete[] m_pItems;
	m_nSize = other.m_nSize;
	m_nCapacity = other.m_nCapacity;
	m_pItems = nullptr;
	if (m_nCapacity > 0)
	{
		m_pItems = new T[m_nCapacity];
		for (int i = 0; i < other.m_nSize; i++)
		{
			m_pItems[i] = other.m_pItems[i];
		}
	}
	return *this;
}

template <typename T>
T &CMyArray<T>::operator[](int index)
{
	if (index < 0 || index >= m_nSize)
	{
		throw std::out_of_range("Out of range!");
	}
	return m_pItems[index];
}

template <typename T>
const T& CMyArray<T>::operator[](int index) const
{
    if (index < 0 || index >= m_nSize)
    {
        throw std::out_of_range("Out of range!");
    }
    return m_pItems[index];
}

template <typename T>
CMyArray<T> &CMyArray<T>::PushBack(const T &item)
{
	if (m_nSize == m_nCapacity)
	{
		int newCapacity = (m_nCapacity == 0) ? 1 : m_nCapacity * 2;
		T *newItem = new T[newCapacity];
		for (int i = 0; i < m_nSize; i++)
		{
			newItem[i] = m_pItems[i];
		}
		delete[] m_pItems;
		m_pItems = newItem;
		m_nCapacity = newCapacity;
	}
	m_pItems[m_nSize] = item;
	m_nSize++;
	return *this;
}

template <typename T>
CMyArray<T> &CMyArray<T>::InsertAt(int index, const T &item)
{
	if (index < 0 || index > m_nSize)
	{
		throw std::out_of_range("Out of range!");
	}
	T temp = item;
	if (m_nSize == m_nCapacity)
	{
		int newCapacity = (m_nCapacity == 0) ? 1 : m_nCapacity * 2;
		T *newItem = new T[newCapacity];
		for (int i = 0; i < m_nSize; i++)
		{
			newItem[i] = m_pItems[i];
		}
		for (int i = index; i < m_nSize; i++)
		{
			newItem[i + 1] = m_pItems[i];
		}
		delete[] m_pItems;
		m_pItems = newItem;
		m_nCapacity = newCapacity;
	}
	else
	{
		for (int i = m_nSize; i > index; i--)
		{
			m_pItems[i] = m_pItems[i - 1];
		}
		m_pItems[index] = temp;
		m_nSize++;
	}
	return *this;
}

template <typename T>
CMyArray<T> &CMyArray<T>::RemoveAt(int index)
{
	if (index < 0 || index > m_nSize)
	{
		throw std::out_of_range("Out of range!");
	}
	for (int i = index; i < m_nSize - 1; i++)
	{
		m_pItems[i] = m_pItems[i + 1];
	}
	m_nSize--;
	return *this;
}

template <typename T>
CMyArray<T> &CMyArray<T>::Clear()
{
	m_nSize = 0;
	return *this;
}

template <typename T>
int CMyArray<T>::GetSize() const
{
	return m_nSize;
}

template <typename T>
bool CMyArray<T>::IsEmpty() const
{
	return m_nSize == 0;
}

template <typename T>
CMyArray<T> &CMyArray<T>::Sort()
{
	for (int i = 0; i < m_nSize - 1; i++)
	{
		for (int j = 0; j < m_nSize - i - 1; j++)
		{

			if (m_pItems[j] > m_pItems[j + 1])
			{
				T temp = m_pItems[j];
				m_pItems[j] = m_pItems[j + 1];
				m_pItems[j + 1] = temp;
			}
		}
	}
	return *this;
}

#endif