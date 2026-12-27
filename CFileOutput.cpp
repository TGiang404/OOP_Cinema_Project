#include "CFileOutput.h"

#include <iomanip>
#include <limits>
#include <locale>
#include <streambuf>

namespace
{
class FieldReader : public std::streambuf
{
public:
    explicit FieldReader(const CMyString& field)
    {
        if (field.Length() != 0)
        {
            char* first = &field[0];
            setg(first, first, first + field.Length());
        }
    }
};

class TextBuffer : public std::streambuf
{
public:
    CMyString ToText()
    {
        m_Bytes.PushBack('\0');
        return CMyString(&m_Bytes[0]);
    }

protected:
    int_type overflow(int_type ch) override
    {
        if (traits_type::eq_int_type(ch, traits_type::eof()))
            return traits_type::not_eof(ch);
        m_Bytes.PushBack(traits_type::to_char_type(ch));
        return ch;
    }

private:
    CMyArray<char> m_Bytes;
};
}

bool SplitCsvFields(const CMyString& line, Fields& fields)
{

    for (int i = 0; i < line.Length(); ++i)
    {
        if (line[i] == '\0')
            return false;
    }

    Fields parts = line.Split(',');
    CMyArray<char> field;
    bool quoted = false;
    for (int i = 0; i < parts.GetSize(); ++i)
    {
        const CMyString& part = parts[i];
        int start = 0;
        if (quoted)
        {
           
            field.PushBack(',');
        }
        else if (part.Length() != 0 && part[0] == '"')
        {
            quoted = true;
            start = 1;
        }

        for (int j = start; j < part.Length(); ++j)
        {
            const char ch = part[j];
            if (quoted && ch == '"')
            {
                if (j + 1 == part.Length())
                {
                    quoted = false;
                    break;
                }
                if (part[j + 1] != '"')
                    return false;
                ++j;
            }
            else if (!quoted && (ch == '"' || ch == '\r' || ch == '\n'))
            {
                return false;
            }
            field.PushBack(ch);
        }

        if (!quoted)
        {
            field.PushBack('\0');
            fields.PushBack(CMyString(&field[0]));
            field.Clear();
        }
    }
    return !quoted;
}

template <typename Number>
bool ReadNumber(const CMyString& field, Number& number)
{
    FieldReader buffer(field);
    std::istream input(&buffer);
    input.imbue(std::locale::classic());
    return (input >> std::noskipws >> number) &&
        input.peek() == std::char_traits<char>::eof();
}

template <typename Number>
CMyString NumberText(Number value)
{
    TextBuffer buffer;
    std::ostream output(&buffer);
    output.exceptions(std::ios::badbit | std::ios::failbit);
    output.imbue(std::locale::classic());
    output << std::setprecision(std::numeric_limits<double>::max_digits10) << value;
    return buffer.ToText();
}

template bool ReadNumber<int>(const CMyString& field, int& number);
template bool ReadNumber<double>(const CMyString& field, double& number);
template CMyString NumberText<int>(int value);
template CMyString NumberText<double>(double value);
