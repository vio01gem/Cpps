#ifndef ARRAY_TPP
#define ARRAY_TPP

// Empty array, no allocation (preventive allocation is forbidden).
template <typename T>
Array<T>::Array()
    : _elements(NULL), _size(0) {}

// new T[n]() -> the () default-initializes (int -> 0, not garbage).
template <typename T>
Array<T>::Array(unsigned int n)
    : _elements(NULL), _size(n)
{
    if (n > 0)
        _elements = new T[n]();
}

// Deep copy: new memory + copy each value (copying only the pointer = shared memory, double delete[]).
template <typename T>
Array<T>::Array(const Array& copy)
    : _elements(NULL), _size(copy._size)
{
    if (_size > 0)
    {
        _elements = new T[_size]();
        for (unsigned int i = 0; i < _size; i++)
            _elements[i] = copy._elements[i];
    }
}

// Deep copy: skip a = a, build new memory first, then delete the old one.
template <typename T>
Array<T>& Array<T>::operator=(const Array& copy)
{
    if (this != &copy)
    {
        T*  fresh = NULL;

        if (copy._size > 0)
        {
            fresh = new T[copy._size]();
            for (unsigned int i = 0; i < copy._size; i++)
                fresh[i] = copy._elements[i];
        }
        delete[] _elements;
        _elements = fresh;
        _size = copy._size;
    }
    return *this;
}

// new[] -> delete[] (safe on NULL).
template <typename T>
Array<T>::~Array()
{
    delete[] _elements;
}

// Check index before touching memory. a[-1] -> huge unsigned -> also caught.
template <typename T>
T& Array<T>::operator[](unsigned int index)
{
    if (index >= _size)
        throw OutOfBoundsException();
    return _elements[index];
}

// Same, for const arrays.
template <typename T>
const T& Array<T>::operator[](unsigned int index) const
{
    if (index >= _size)
        throw OutOfBoundsException();
    return _elements[index];
}

template <typename T>
unsigned int Array<T>::size() const
{
    return _size;
}

template <typename T>
const char* Array<T>::OutOfBoundsException::what() const throw()
{
    return "Index is out of bounds!";
}

#endif
