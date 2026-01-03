#pragma once
#include "Arduino.h"
template<typename T>
struct IVector3
{
    T x;
    T y;
    T z;

    IVector3<T> operator+(const IVector3<T>& vec )
    {
        return 
        {
            this->x + vec.x,
            this->y + vec.y,
            this->z + vec.z
        };
    }
};

template<typename T>
struct IVector2
{
    T x;
    T y;

    IVector2<T> operator+(const IVector2<T>& vec )
    {
        return 
        {
            this->x + vec.x,
            this->y + vec.y,
        };
    }
};

