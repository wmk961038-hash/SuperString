#pragma once
#include <bits/stdc++.h>
#include <cassert>
#define ASSERT(condition, message) assert((condition) && (message))
// 用数组初始化
template <typename T>
class VECTOR
{
public:
    // 基础构造
    explicit VECTOR(const T *pdata = nullptr, const size_t &length = 0, const size_t &capacity = 0) : _pdata(nullptr), _length(length), _capacity(capacity)
    {
        if (length > capacity)
        {
            throw std::invalid_argument("length必须小于等于capacity");
        }
        if (capacity != 0)
        {
            this->_pdata = new T[capacity];
            if (length != 0)
            {
                std::copy(pdata, pdata + length, _pdata);
                this->_length = length;
            }
        }
    };
    // 从另一个对象构造
    VECTOR(const VECTOR &other) : _pdata(nullptr), _length(other._length), _capacity(other._capacity)
    {
        this->_pdata = new T[other._capacity];
        std::copy(other._pdata, other._pdata + other._length, this->_pdata);
    }
    // 从另一个对象赋值
    VECTOR &operator=(const VECTOR &other)
    {
        if (this != &other)
        {
            delete[] this->_pdata;
            this->_pdata = new T[other._capacity];
            std::copy(other._pdata, other._pdata + other._length, this->_pdata);
            this->_capacity = other._capacity;
            this->_length = other._length;
        }
        return *this;
    }

    ~VECTOR()
    {
        delete[] this->_pdata;
    }

    T *getPdata() const
    {
        return this->_pdata;
    }

    void printData() const
    {
        // 要求T必须重载 << 运算符
        for (int i = 0; i < this->_length; i++)
        {
            if (i != this->_length - 1)
            {
                std::cout << *(this->_pdata + i) << ' ';
            }
            else
            {
                std::cout << *(this->_pdata + i);
            }
        }
        std::cout << std::endl;
    }

    size_t getLength() const
    {
        return this->_length;
    }

    size_t getCapacity() const
    {
        return this->_capacity;
    }

    virtual void setpdata(const T *pdata, const size_t &length, const size_t &capacity)
    {
        if (length > capacity)
        {
            throw std::invalid_argument("length必须小于等于capacity");
        }
        this->_length = length;
        this->_capacity = capacity;
        T* newdata=new T[capacity];
        std::copy(pdata,pdata+length,newdata);
        delete this->_pdata;
        this->_pdata=newdata;
    }

    //=====================================================================
    virtual bool isEmpty() const
    {
        return (this->_length == 0);
    }

    size_t length() const
    {
        return this->getLength();
    }

    T &operator[](int i) const
    {
        ASSERT(i >= 0 && i < this->_capacity, "the index value must be lower than the capacity!");
        return this->_pdata[i];
    }

    void printInfo() const
    {
        std::cout << "Data: ";
        (*this).printData();
        std::cout << "Length: " << this->_length << std::endl;
        std::cout << "Capacity: " << this->_capacity << std::endl;
    }

    long long find(const T target) const
    {
        for (long long i = 0; i < this->_length; i++)
        {
            if (this->_pdata[i] == target)
            {
                return i;
            }
        }
        return -1;
    }

protected:
    T *_pdata;
    size_t _length;
    size_t _capacity;
};