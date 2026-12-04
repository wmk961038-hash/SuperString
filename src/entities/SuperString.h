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

    const char *c_str()
    {
        return this->_pdata;
    }

    // [start,end]
    SuperString substr(size_t start, size_t end) const
    {
        char *result_pdata = new char[end - start + 2];
        size_t result_length = end - start + 1;
        size_t result_capacity = end - start + 2;
        std::copy(this->_pdata + start, this->_pdata + end + 1, result_pdata);
        SuperString result(result_pdata, result_length, result_capacity);
        return result;
    }

    SuperString& resize(int size = 0)
    {
    }

    // 友元函数重载运算符
};