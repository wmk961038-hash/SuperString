#pragma once
#include <bits/stdc++.h>
#include "VECTOR.h"

// 存储时在最后一个元素增加'\0'，capacity包括末尾的'\0'
// pdata 必然不是nullptr，所有空字符串用{{'\0'},0,1}
class SuperString : public VECTOR<char>
{
public:
    explicit SuperString(const char *pdata, const size_t &size, const size_t &capacity) : VECTOR<char>(pdata, size, capacity)
    {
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

    const char *c_str()
    {
        return this->_pdata;
    }
};