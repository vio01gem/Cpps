#ifndef ARRAY_TPP
#define ARRAY_TPP

// Every function starts with "template <typename T>" and "Array<T>::",
// because each one belongs to the template, not to one specific type.

// Default constructor: empty array.
// Subject: "preventive allocation is forbidden" -> we allocate NOTHING here.
template <typename T>
Array<T>::Array()
    : _elements(NULL), _size(0) {}

// Constructor with n: new T[n]() -> the () at the end = "initialize by default".
// For int that means 0 (without the () they would be random garbage).
template <typename T>
Array<T>::Array(unsigned int n)
    : _elements(NULL), _size(n)
{
    if (n > 0)
        _elements = new T[n]();
}

// Copy constructor: NEW memory, then copy each value one by one (deep copy).
// If we only copied the pointer, both arrays would share the same memory
// -> changing one would change the other, and delete[] would run twice.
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

// Assignment operator: deep copy into an array that ALREADY exists.
//  1. protect against  a = a;
//  2. build the new memory FIRST (if new throws, our old array is still OK)
//  3. only then delete the old memory and take the new one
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

// Destructor: new[] -> delete[]. (delete[] on NULL is safe, it does nothing.)
template <typename T>
Array<T>::~Array()
{
    delete[] _elements;
}

// operator[]: check the index BEFORE touching memory.
// index is unsigned -> a[-1] becomes a HUGE number -> also caught by ">= _size".
template <typename T>
T& Array<T>::operator[](unsigned int index)
{
    if (index >= _size)
        throw OutOfBoundsException();
    return _elements[index];
}

// Same thing, for const arrays (read-only).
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

// Exception what() method
template <typename T>
const char* Array<T>::OutOfBoundsException::what() const throw()
{
    return "Index is out of bounds!";
}

#endif
