#pragma once
#include <bits/stdc++.h>
#include "VECTOR.h"

//不希望在元素中增加'/0'
class SuperString : public VECTOR<char>
{
public:
    SuperString(char *pdata = nullptr, const size_t &size = 0, const size_t &capacity = 0) : VECTOR<char>(pdata, size, capacity) {}

    SuperString(const SuperString &other) : VECTOR<char>(other._pdata, other._size, other._capacity) {}

    SuperString &operator=(const SuperString &other)
    {
        if (this != &other)
        {
            this->_pdata = new char[other._capacity];
            std::copy(other._pdata, other._pdata + other._size, this->_pdata);
            this->_size = other._size;
            this->_capacity = other._capacity;
        }
        return *this;
    }

    // const char* c_str(){
    //     static char* presult=new char[this->_size+1];
    //     std::copy(this->_pdata,this->_pdata+this->_size,presult);
    //     presult[this->_size+1]='/0';
    //     return presult;
    // }
};