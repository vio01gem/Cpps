#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <iostream>
#include <string>

/*
    ScalarConverter = a "toolbox" class.
    - Subject: it must contain ONLY ONE static method -> convert().
      (All the little helpers live in ScalarConverter.cpp as normal functions, NOT in the class.)
    - Subject: it must NOT be instantiable -> every constructor is PRIVATE.
      You just call:  ScalarConverter::convert("42");

    How convert() works:
        "42.0f"                  <- a string typed by the user
           |
           v
        detectType()             <- what does the string LOOK like? char / int / float / double
           |
           v
        string -> real type      <- e.g. "42.0f" becomes a real float 42.0f
           |
           v
        static_cast to the 3 other types, then print all 4
*/
class ScalarConverter
{
	private:
		ScalarConverter(); // Private - nobody outside can create a ScalarConverter.
		ScalarConverter(const ScalarConverter& copy); // Private - nobody can copy one either.
		ScalarConverter& operator=(const ScalarConverter& copy);
		~ScalarConverter();

	public:
		static void	convert(const std::string& literal); // static - belongs to the CLASS, so no object is needed to call it.
};

#endif
