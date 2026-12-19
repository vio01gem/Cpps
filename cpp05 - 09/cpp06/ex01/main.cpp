#include "Serializer.hpp"
#include <iostream>

/*
    The test the subject wants:
        Data* ptr  ->  serialize  ->  uintptr_t  ->  deserialize  ->  Data* back
    The pointer we get back must be EQUAL to the original one.
*/

int main()
{
    std::cout << "========== Create a Data Object ==========\n";
    Data    student;

    student.id = 42;
    student.name = "hajmoham";
    student.score = 125.5;

    Data*   original = &student;

    std::cout << "Address : " << original << std::endl;
    std::cout << "id      : " << original->id << std::endl;
    std::cout << "name    : " << original->name << std::endl;
    std::cout << "score   : " << original->score << std::endl;


    std::cout << "\n========== Serialize (pointer -> number) ==========\n";
    uintptr_t   raw = Serializer::serialize(original);

    std::cout << "raw (decimal) : " << raw << std::endl;
    std::cout << "raw (hex)     : 0x" << std::hex << raw << std::dec << std::endl; // same digits as the address above


    std::cout << "\n========== Deserialize (number -> pointer) ==========\n";
    Data*   back = Serializer::deserialize(raw);

    std::cout << "Address : " << back << std::endl;
    std::cout << "id      : " << back->id << std::endl;
    std::cout << "name    : " << back->name << std::endl;
    std::cout << "score   : " << back->score << std::endl;


    std::cout << "\n========== Compare the Two Pointers ==========\n";
    if (back == original)
        std::cout << "OK: deserialize(serialize(ptr)) == ptr" << std::endl;
    else
        std::cout << "KO: the pointers are different!" << std::endl;


    std::cout << "\n========== Same Object, Not a Copy ==========\n";
    back->name = "Changed through back";   // change it using the NEW pointer...

    std::cout << "student.name is now: " << student.name << std::endl;   // ...and the ORIGINAL object changed

    return 0;
}
