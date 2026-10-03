#include "Fixed.hpp"

// Just assign the _fixedValue to a (0) when calling the constructor.
Fixed::Fixed() : _fixedValue(0) {
    std::cout << "Default constructor called." << std::endl;
}

// Copy constructor: Initializes a new object as a copy of an existing object.
// Copies the raw _fixedValue from the other object to ensure the new object has the same value
Fixed::Fixed(const Fixed &other) : _fixedValue(other._fixedValue) {
    std::cout << "Copy constructor called." << std::endl;
}

// Copy assignment operator: Assigns the value of one existing object to another existing object. 
// Returns a reference to the current object to allow for chained assignments (e.g., a = b = c).
Fixed &Fixed::operator=(const Fixed &other) {
    std::cout << "Copy assignment operator called." << std::endl;
    if (this != &other) { // we are checking if eg. a != a to avoid self assignment
        _fixedValue = other.getRawBits();
    }
    return *this;
}

Fixed::~Fixed() {
    std::cout << "Destructor called." << std::endl;
}

int Fixed::getRawBits(void) const {
    std::cout << "getRawBits member function called." << std::endl;
    return _fixedValue;
}

void Fixed::setRawBits(int const raw) {
    _fixedValue = raw;
}