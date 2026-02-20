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

Fixed &Fixed::operator=(const Fixed &other) {
    std::cout << "Copy assignment operator called." << std::endl;
    if (this != &other) {
        _fixedValue = other.getRawBits();
    }
    return *this;
}

Fixed Fixed::operator+(const Fixed &other) const {
    return Fixed(this->toFloat() + other.toFloat());
}

Fixed Fixed::operator-(const Fixed &other) const {
    return Fixed(this->toFloat() - other.toFloat());
}

Fixed Fixed::operator*(const Fixed &other) const {
    return Fixed(this->toFloat() * other.toFloat());
}

Fixed Fixed::operator/(const Fixed &other) const {
    return Fixed(this->toFloat() / other.toFloat());
}

Fixed &Fixed::operator++() {
    _fixedValue++;
    return *this;
}

Fixed Fixed::operator++(int) {
    Fixed temp = *this;
    _fixedValue++;
    return temp;
}

Fixed &Fixed::operator--() {
    _fixedValue--;
    return *this;
}

Fixed Fixed::operator--(int) {
    Fixed temp = *this;
    _fixedValue--;
    return temp;
}

bool Fixed::operator>(const Fixed &other) const {
    return _fixedValue > other._fixedValue;
}

bool Fixed::operator<(const Fixed &other) const {
    return _fixedValue < other._fixedValue;
}

bool Fixed::operator>=(const Fixed &other) const {
    return _fixedValue >= other._fixedValue;
}

bool Fixed::operator<=(const Fixed &other) const {
    return _fixedValue <= other._fixedValue;
}

bool Fixed::operator==(const Fixed &other) const {
    return _fixedValue == other._fixedValue;
}

bool Fixed::operator!=(const Fixed &other) const {
    return _fixedValue != other._fixedValue;
}

Fixed &Fixed::min(Fixed &a, Fixed &b) {
    return (a < b) ? a : b;
}

const Fixed &Fixed::min(const Fixed &a, const Fixed &b) {
    return (a < b) ? a : b;
}

Fixed &Fixed::max(Fixed &a, Fixed &b) {
    return (a > b) ? a : b;
}

const Fixed &Fixed::max(const Fixed &a, const Fixed &b) {
    return (a > b) ? a : b;
}

std::ostream& operator<<(std::ostream& os, const Fixed& fixed) {
    os << fixed.toFloat();
    return os;
}