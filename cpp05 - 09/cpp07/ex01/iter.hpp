#ifndef ITER_HPP
#define ITER_HPP

#include <cstddef>  // size_t, NULL
#include <iostream>
#include <string>
#include <cctype>   // std::toupper

// Calls function(array[i]) on every element.
// T = element type, F = function type.
// const array -> T becomes "const int" -> only const-reference functions compile.
template <typename T, typename F>
void	iter(T* array, const size_t length, F function)
{
    if (array == NULL)
        return;
    for (size_t i = 0; i < length; i++)
        function(array[i]);
}

#endif
