#ifndef WHATEVER_HPP
#define WHATEVER_HPP

#include <iostream>
#include <string>

// Templates must be in the header: the compiler needs the full code to build each type's version.

// Swaps a and b (references -> changes the real variables).
template <typename T>
void	swap(T& a, T& b)
{
    T	tmp = a;

    a = b;
    b = tmp;
}

// Returns the smallest. Equal -> returns b (the second).
template <typename T>
const T&	min(const T& a, const T& b)
{
    if (a < b)
        return a;
    return b;
}

// Returns the greatest. Equal -> returns b (the second).
template <typename T>
const T&	max(const T& a, const T& b)
{
    if (a > b)
        return a;
    return b;
}

#endif
