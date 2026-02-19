#include "Fixed.hpp"

int main( void ) {

    Fixed a; // Default constructor called, _fixedValue initialized to 0
    Fixed b( a ); // Copy constructor called, b._fixedValue initialized to a._fixedValue (0)
    Fixed c; // Default constructor called, _fixedValue initialized to 0

    c = b; // copy assignment operator called, c._fixedValue set to b._fixedValue (0)

    std::cout << a.getRawBits() << std::endl;
    std::cout << b.getRawBits() << std::endl;
    std::cout << c.getRawBits() << std::endl;
    
    return 0; 

}