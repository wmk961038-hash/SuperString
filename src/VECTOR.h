#pragma once
#include <bits/stdc++.h>
#include <cassert>
// 用数组初始化
template <typename T>
class VECTOR
{
public:
    explicit VECTOR(T *pdata = nullptr, const size_t &size = 0, const size_t &capacity = 0) : _pdata(nullptr), _size(size), _capacity(capacity)
    {
        assert(size <= capacity);
        if (capacity != 0)
        {
            this->_pdata = new T[capacity];
            if (size != 0)
            {
                std::copy(pdata, pdata + size, _pdata);
                this->_size = size;
            }
        }
    };

    VECTOR(T *pdata=nullptr){
        
    }

    VECTOR(const VECTOR &other) : _pdata(nullptr), _size(other._size), _capacity(other._capacity)
    {
        this->_pdata = new T[other._capacity];
        std::copy(other._pdata, other._pdata + other._size, this->_pdata);
    }

    VECTOR &operator=(const VECTOR &other)
    {
        if (this != &other)
        {
            delete[] this->_pdata;
            this->_pdata = new T[other._capacity];
            std::copy(other._pdata, other._pdata + other._size, this->_pdata);
            this->_capacity = other._capacity;
            this->_size = other._size;
        }
        return *this;
    }

    ~VECTOR(){
        delete[] this->_pdata;
    }

    T *getPdata() const
    {
        return this->_pdata;
    }

    void showData() const
    {
        for (int i = 0; i < this->_size; i++)
        {
            if (i != this->_size - 1)
            {
                std::cout << *(this->_pdata + i) << ',';
            }
            else
            {
                std::cout << *(this->_pdata + i);
            }
        }
        std::cout << std::endl;
    }

    size_t getSize() const
    {
        return this->_size;
    }

    size_t getCapacity() const
    {
        return this->_capacity;
    }

    void setpdata(T *pdata, const size_t &size, const size_t &capacity)
    {
        this->_size = size;
        this->_capacity = capacity;
        this->_pdata = new T[capacity];
        std::copy(pdata, pdata + size, this->_pdata);
    }
    

protected:
    T *_pdata;
    size_t _size;
    size_t _capacity;
};