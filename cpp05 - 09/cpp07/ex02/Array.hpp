#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <exception>
#include <cstddef> // NULL

/*
    Array<T> = a class TEMPLATE. Like a normal array, but:
    - it knows its own size          -> size()
    - it checks every index          -> [] throws if out of bounds
    - copying it makes a REAL copy   -> "deep copy", the two arrays never share memory

    Memory picture for Array<int> a(3):

        a._elements ---> [ 0 ][ 0 ][ 0 ]     (made with new int[3](), on the heap)
        a._size = 3

    The function bodies are in Array.tpp (subject allows it).
    It is included at the BOTTOM of this file, because templates must be visible
    from the header (the compiler needs the full code when you write Array<int>).
*/
template <typename T>
class Array
{
	private:
		T*				_elements; // pointer to the first element (NULL when empty)
		unsigned int	_size;

	public:
		Array(); // Empty array: no memory at all.
		Array(unsigned int n); // n elements, each one default-initialized.
		Array(const Array& copy); // Deep copy.
		Array& operator=(const Array& copy); // Deep copy.
		~Array(); // delete[] - every new[] needs its delete[].

		T&				operator[](unsigned int index); // NON-const array -> you can read AND write: a[0] = 5;
		const T&		operator[](unsigned int index) const; // CONST array -> you can only read
		unsigned int	size() const; // const - promises not to change the array.

		class OutOfBoundsException : public std::exception // Thrown by [] when index >= size.
		{
		public:
			virtual const char* what() const throw();
		};
};

#include "Array.tpp"

#endif
