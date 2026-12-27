#pragma once

#include "CMyString.h"
using Fields = CMyArray<CMyString>;

bool SplitCsvFields(const CMyString& line, CMyArray<CMyString>& fields);

template <typename Number>
bool ReadNumber(const CMyString& field, Number& number);

template <typename Number>
CMyString NumberText(Number value);
