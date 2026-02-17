#include <iostream>
#include <string>

int main(void){
    std::string string = "HI THIS IS BRAIN";
    std::string *stringPTR = &string; 
    std::string &stringREF = string;

    std::cout << ">> ADDRESSES <<" << std::endl;
    std::cout << "Memory address of the string variable: " << &string << std::endl;
    std::cout << "Memory address held by stringPTR: " << stringPTR << std::endl;
    std::cout << "Memory address held by stringREF: " << &stringREF << std::endl;

    std::cout << ">> VALUES <<" << std::endl;
    std::cout << "Value of the string variable: " << string << std::endl;
    std::cout << "Value pointed to by stringPTR: " << *stringPTR << std::endl;
    std::cout << "Value pointed to by stringREF: " << stringREF << std::endl;  

    return 0;
}

//Notes:
// - A pointer is a variable that holds the memory address of another variable. It can be reassigned to point to different variables.
// - A reference is basically the same as the variable it references. 
//   It cannot be null and must be initialized when declared. Once set, it cannot be changed to reference another variable. 
//   It is an alias for the original variable.