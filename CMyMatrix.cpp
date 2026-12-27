#ifndef CMYMATRIX_CPP_INCLUDED
#define CMYMATRIX_CPP_INCLUDED

#include "CMyMatrix.h"
#include <stdexcept>
template <typename T>
CMyMatrix<T>::CMyMatrix()
{
	this->m_pGrid = nullptr;
	this->m_nRows = 0;
	this->m_nCols = 0;
}

template <typename T>
CMyMatrix<T>::CMyMatrix(int rows, int cols)
	: CMyMatrix()
{
	if (rows > 0 && cols > 0)
	{
		m_pGrid = new T *[rows] {};
		m_nRows = rows;
		m_nCols = cols;

		for (int i = 0; i < m_nRows; i++)
		{
			m_pGrid[i] = new T[m_nCols]{};
		}
	}
}

template <typename T>
CMyMatrix<T>::CMyMatrix(const CMyMatrix<T> &other)
	: CMyMatrix(other.m_nRows, other.m_nCols)
{
	for (int i = 0; i < m_nRows; i++)
	{
		for (int j = 0; j < m_nCols; j++)
		{
			m_pGrid[i][j] = other.m_pGrid[i][j];
		}
	}
}

template <typename T>
CMyMatrix<T>::~CMyMatrix()
{
	for (int i = 0; i < m_nRows; i++)
	{
		delete[] m_pGrid[i];
	}
	delete[] m_pGrid;
	m_pGrid = nullptr;
}

template <typename T>
CMyMatrix<T> &CMyMatrix<T>::operator=(const CMyMatrix<T> &other)
{
	if (this != &other)
	{
		CMyMatrix<T> temp(other);
		for (int i = 0; i < m_nRows; i++)
		{
			delete[] m_pGrid[i];
		}
		delete[] m_pGrid;

		m_pGrid = temp.m_pGrid;
		m_nRows = temp.m_nRows;
		m_nCols = temp.m_nCols;

		temp.m_pGrid = nullptr;
		temp.m_nRows = 0;
		temp.m_nCols = 0;
	}
}

template <typename T>
const T& CMyMatrix<T>::GetAt(int row, int col) const
{
	if (row < 0 || row >= m_nRows || col < 0 || col >= m_nCols)
	{
		throw std::out_of_range("Out of range!");
	}

	return m_pGrid[row][col];
}

template <typename T>
CMyMatrix<T> &CMyMatrix<T>::SetAt(int row, int col, const T &value)
{
	if (row < 0 || row >= m_nRows || col < 0 || col >= m_nCols)
	{
		throw std::out_of_range("Out of range!");
	}

	m_pGrid[row][col] = value;
	return *this;
}

template <typename T>
CMyMatrix<T> &CMyMatrix<T>::Resize(int newRows, int newCols)
{
	if (newRows == m_nRows && newCols == m_nCols)
	{
		return *this;
	}

	CMyMatrix<T> temp(newRows, newCols);

	for (int i = 0; i < m_nRows && i < temp.m_nRows; i++)
	{
		for (int j = 0; j < m_nCols && j < temp.m_nCols; j++)
		{
			temp.m_pGrid[i][j] = m_pGrid[i][j];
		}
	}

	for (int i = 0; i < m_nRows; i++)
	{
		delete[] m_pGrid[i];
	}
	delete[] m_pGrid;

	m_pGrid = temp.m_pGrid;
	m_nRows = temp.m_nRows;
	m_nCols = temp.m_nCols;

	temp.m_pGrid = nullptr;
	temp.m_nRows = 0;
	temp.m_nCols = 0;

	return *this;
}

template<typename T>
int CMyMatrix<T>::GetRows() const
{
	return m_nRows;
}

template<typename T>
int CMyMatrix<T>::GetCols() const
{
	return m_nCols;
}

#endif