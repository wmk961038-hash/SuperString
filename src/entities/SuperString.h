#pragma once
#include <bits/stdc++.h>
#include "VECTOR.h"

// 存储时在最后一个元素增加'\0'，capacity包括末尾的'\0'
// pdata 必然不是nullptr，所有空字符串用{{'\0'},0,1}
class SuperString : public VECTOR<char>
{
public:
    explicit SuperString(const char *pdata, const size_t &length, const size_t &capacity) : VECTOR<char>(pdata, length, capacity)
    {
        if (length >= capacity)
        {
            throw std::invalid_argument("length必须小于capacity");
        }
        for (int i = this->_length; i < this->_capacity; i++)
        {
            this->_pdata[i] = '\0'; // 使用string风格，将所有处于[size,capacity-1]之间的所有字符赋值为'\0'
        }
    }

    explicit SuperString(const char *pdata = "") : SuperString(pdata, std::strlen(pdata), std::strlen(pdata) + 1)
    {
    }

    SuperString(const SuperString &other) : VECTOR<char>(other._pdata, other._length, other._capacity)
    {
        for (int i = this->_length; i < this->_capacity; i++)
        {
            this->_pdata[i] = '\0'; // 使用string风格，将所有处于[size,capacity-1]之间的所有字符赋值为'\0'
        }
    }

    SuperString(SuperString &&other) noexcept
    {
        this->_pdata = other._pdata;
        other._pdata = nullptr;
        this->_length = other._length;
        other._length = 0;
        this->_capacity = other._capacity;
        other._capacity = 0;
    }

    SuperString &operator=(SuperString &&other) noexcept
    {
        if (this != &other)
        {
            delete[] this->_pdata;
            this->_pdata = other._pdata;
            other._pdata = nullptr;
            this->_length = other._length;
            other._length = 0;
            this->_capacity = other._capacity;
            other._capacity = 0;
        }
        return *this;
    }

    SuperString &operator=(const SuperString &other)
    {
        if (this != &other)
        {
            this->_pdata = new char[other._capacity];
            std::copy(other._pdata, other._pdata + other._length, this->_pdata);
            this->_length = other._length;
            this->_capacity = other._capacity;
            for (int i = this->_length; i < this->_capacity; i++)
            {
                this->_pdata[i] = '\0'; // 使用string风格，将所有处于[size,capacity-1]之间的所有字符赋值为'\0'
            }
        }
        return *this;
    }

    SuperString operator+(const SuperString &other) const
    {
        const size_t newLength = this->_length + other._length;
        SuperString result("", 0, newLength + 1);

        std::copy_n(this->_pdata, this->_length, result._pdata);
        std::copy_n(other._pdata, other._length,
                    result._pdata + this->_length);

        result._pdata[newLength] = '\0';
        result._length = newLength;

        return result;
    }

    ~SuperString()
    {
        // std::cout << "Destructor is called" << std::endl;
    }

    // 字符串内容相等即可，不需要地址相同
    bool operator==(const SuperString &other)
    {
        bool flag_1 = this->_capacity == other._capacity;
        bool flag_2 = this->_length == other._length;
        bool flag_3 = strcmp(this->_pdata, other._pdata) == 0;
        return flag_1 && flag_2 && flag_3;
    }

    bool operator!=(const SuperString &other)
    {
        return (this->_capacity != other._capacity) || (this->_length != other._length) || !(strcmp(this->_pdata, other._pdata) == 0);
    }

    const char *c_str() const
    {
        return this->_pdata;
    }

    // [start,end]
    SuperString substr(size_t start, size_t end) const
    {
        if (start < 0)
        {
            throw std::out_of_range("start必须大于等于0");
        }
        if (end > this->_length - 1)
        {
            throw std::out_of_range("end必须小于等于SuperString长度");
        }
        if (start > end)
        {
            throw std::invalid_argument("end必须大于等于start");
        }
        char *result_pdata = new char[end - start + 2];
        size_t result_length = end - start + 1;
        size_t result_capacity = end - start + 2;
        std::copy(this->_pdata + start, this->_pdata + end + 1, result_pdata);
        SuperString result(result_pdata, result_length, result_capacity);
        return result;
    }

    void resize(int size)
    {
        if (size < 0)
        {
            throw std::out_of_range("resize中传入的目标大小不得小于0");
        }
        char *newdata = new char[size + 1];
        if ((size <= this->_length - 1) && (size >= 0))
        {
            std::copy(this->_pdata, this->_pdata + size, newdata);
            this->_length = size;
        }
        else
        {
            std::copy(this->_pdata, this->_pdata + this->_length, newdata);
        }
        delete[] this->_pdata;
        this->_pdata = newdata;
        this->_capacity = size + 1;
        for (int i = this->_length; i < this->_capacity; i++)
        {
            this->_pdata[i] = '\0'; // 使用string风格，将所有处于[size,capacity-1]之间的所有字符赋值为'\0'
        }
    }

    friend std::ostream &operator<<(std::ostream &out, const SuperString &superString)
    {
        out << superString.c_str();
        return out;
    }

    friend std::istream &operator>>(std::istream &in, SuperString &superString)
    {
        std::string newString;
        in >> newString;
        SuperString newSuperString(newString.c_str());
        superString = std::move(newSuperString);
        return in;
    }

    void setpdata(const char *pdata, const size_t &length, const size_t &capacity) override
    {
        if (length >= capacity)
        {
            throw std::invalid_argument("length必须小于capacity");
        }
        this->_length = length;
        this->_capacity = capacity;
        char* newdata=new char[capacity];
        std::copy(pdata,pdata+length,newdata);
        delete this->_pdata;
        this->_pdata=newdata;
    }
};