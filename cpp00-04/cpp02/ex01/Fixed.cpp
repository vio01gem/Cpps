#include "Fixed.hpp"

Fixed::Fixed() : _fixedValue(0) {
    std::cout << "Default constructor called." << std::endl;
}

Fixed::Fixed(const Fixed &other) : _fixedValue(other._fixedValue) {
    std::cout << "Copy constructor called." << std::endl;
}

Fixed::Fixed(const int num) {
    std::cout << "Int constructor called" << std::endl;
    _fixedValue = num << _fractionalBits; // Shift left to store in fixed-point format
}

Fixed::Fixed(const float num) {
    std::cout << "Float constructor called" << std::endl;
    _fixedValue = roundf(num * (1 << _fractionalBits)); // Multiply by scaling factor and round
}

Fixed &Fixed::operator=(const Fixed &other) {
    std::cout << "Copy assignment operator called." << std::endl;
    if (this != &other) {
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

float Fixed::toFloat() const {
    return static_cast<float>(_fixedValue) / (1 << _fractionalBits);
}

int Fixed::toInt() const {
    return _fixedValue >> _fractionalBits;
}

std::ostream& operator<<(std::ostream& os, const Fixed& fixed) {
    os << fixed.toFloat();
    return os;
}