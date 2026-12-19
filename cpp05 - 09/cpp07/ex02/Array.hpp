#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <exception>
#include <cstddef>  // NULL
#include <iostream>
#include <string>
#include <cstdlib>  // std::rand, std::srand
#include <ctime>    // std::time

// Array<T>: knows its size, checks every index, copies are deep (never share memory).
// Bodies are in Array.tpp, included at the bottom (templates must be visible from the header).
template <typename T>
class Array
{
	private:
		T*				_elements; // NULL when empty
		unsigned int	_size;

	public:
		Array(); // no allocation
		Array(unsigned int n); // n elements, default-initialized
		Array(const Array& copy); // deep copy
		Array& operator=(const Array& copy); // deep copy
		~Array();

		T&				operator[](unsigned int index); // read + write
		const T&		operator[](unsigned int index) const; // read only
		unsigned int	size() const;

		class OutOfBoundsException : public std::exception
		{
		public:
			virtual const char* what() const throw();
		};
};

#include "Array.tpp"

#endif
