#ifndef ITER_HPP
#define ITER_HPP

#include <cstddef> // size_t

/*
    iter(array, length, function)  ->  calls function(array[i]) on every element.

        array:     [ 1 ][ 2 ][ 3 ]
                     |    |    |
        function:   f(1) f(2) f(3)

    TWO template types:
        T -> the type of the elements      (int, std::string, const int...)
        F -> the type of the function      (a normal function OR a template like print<int>)

    const vs non-const (the subject's hint):
        int        arr[3];  -> T = int        -> function can CHANGE the elements (int&)
        const int  arr[3];  -> T = const int  -> function can only READ them (const int&)
    One template handles both, because T itself can become "const int".
    If you pass a function that changes things on a const array -> compile error (good, that's safe).
*/
template <typename T, typename F>
void	iter(T* array, const size_t length, F function)
{
    if (array == NULL) // nothing to walk through
        return;
    for (size_t i = 0; i < length; i++)
        function(array[i]);
}

#endif
