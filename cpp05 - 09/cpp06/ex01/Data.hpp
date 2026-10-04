#ifndef DATA_HPP
#define DATA_HPP

#include <string>

/*
    Data = the thing we point to.
    The subject only says it must NOT be empty (it needs data members).
*/
struct Data
{
	int			id;
	std::string	name;
	double		score;
};

#endif
