#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>

class Fixed {
private:
    int _fixedValue;
    static const int _fractionalBits = 8; 
    // why 8? we want to represent the fractional part of the number using 8 bits, which allows us to have a resolution of 1/256 (2^8) for the fractional part. This means that we can represent numbers with a precision of up to 1/256, which is sufficient for many applications that require fixed-point arithmetic.

public:
    Fixed(); //Default constructor
    Fixed(const Fixed &other); // Copy constructor
    Fixed &operator=(const Fixed &other); // Copy assignment operator
    ~Fixed();

    int getRawBits(void) const;
    void setRawBits(int const raw);
};

#endif
