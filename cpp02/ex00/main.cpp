#include "Fixed.hpp"

//Notes:
// We learned about 2 things
// 1. copy constructor: Initializes a new object as a copy of an existing object.
// 2. copy assignment operator: Assigns the value of one existing object to another existing without changing the pointer of the object. 
// Returns a reference to the current object to allow for chained assignments (e.g., a = b = c).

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

// int main( void ) {

//     Fixed a;
//     std::cout << a.getRawBits() << std::endl; // should print 0, as a is default initialized
//     a.setRawBits(10); // a._fixedValue is now 10
//     std::cout << a.getRawBits() << std::endl; // should print 10
//     Fixed b( a );
//     std::cout << b.getRawBits() << std::endl; // should print 10, as b is a copy of a
//     Fixed c;
//     std::cout << c.getRawBits() << std::endl; // should print 0, as c is default initialized
//     b.setRawBits(90); // b._fixedValue is now 90, a._fixedValue should still be 10
//     c = b; // c._fixedValue is now 90, as c is assigned the value of b
//     std::cout << a.getRawBits() << std::endl;
//     std::cout << b.getRawBits() << std::endl;
//     std::cout << c.getRawBits() << std::endl;
    
//     return 0; 
// }