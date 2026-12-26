#pragma once

template <typename T>
class CMyMatrix
{
public:
	CMyMatrix();
	CMyMatrix(int rows, int cols);
	CMyMatrix(const CMyMatrix<T>& other);
	~CMyMatrix();
	CMyMatrix<T>& operator=(const CMyMatrix<T>& other);
	const T& GetAt(int row, int col) const;
	CMyMatrix<T>& SetAt(int row, int col, const T& value);
	CMyMatrix<T>& Resize(int newRows, int newCols);
	int GetRows() const;
	int GetCols() const;
private:
	T** m_pGrid;
	int m_nRows;
	int m_nCols;
};

#include "CMyMatrix.cpp"

