#include "Serializer.hpp"

/*
    The cast used in this exercise: reinterpret_cast
    - static_cast can NOT turn a pointer into a number (the compiler refuses).
    - reinterpret_cast keeps the exact same bits and just reads them as another type.
      That's exactly what we want: the address stays the same, only its "label" changes.
*/

// Orthodox Canonical Form - all private, they exist only so nobody can create the class.
Serializer::Serializer() {}

Serializer::Serializer(const Serializer& copy)
{
    (void)copy;
}

Serializer& Serializer::operator=(const Serializer& copy)
{
    (void)copy;
    return *this;
}

Serializer::~Serializer() {}

// reinterpret_cast - "read these same bits as another type".
// The address does not change, only how we look at it (pointer -> number).
uintptr_t Serializer::serialize(Data* ptr)
{
    return reinterpret_cast<uintptr_t>(ptr);
}

// Same trick backwards (number -> pointer).
Data* Serializer::deserialize(uintptr_t raw)
{
    return reinterpret_cast<Data*>(raw);
}
