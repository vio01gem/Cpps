#ifndef SERIALIZER_HPP
#define SERIALIZER_HPP

#include <stdint.h> // uintptr_t - an unsigned int big enough to hold any pointer (C++98: from <stdint.h>)
#include "Data.hpp"

/*
    Serializer = a "toolbox" class, same idea as ScalarConverter.
    - Constructors are PRIVATE -> you can't create one.
    - You only use its two static functions:

        Data*  ---- serialize() ---->  uintptr_t     (address as a number)
        Data*  <--- deserialize() ---  uintptr_t     (number back to an address)

    Nothing is copied. Only the ADDRESS travels.
*/
class Serializer
{
	private:
		Serializer(); // Private - the class must NOT be instantiable.
		Serializer(const Serializer& copy);
		Serializer& operator=(const Serializer& copy);
		~Serializer();

	public:
		static uintptr_t	serialize(Data* ptr); // pointer -> number
		static Data*		deserialize(uintptr_t raw); // number -> pointer
};

#endif
