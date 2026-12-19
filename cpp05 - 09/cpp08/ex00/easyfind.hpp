#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <algorithm>
#include <exception>

// Thrown when the value is not in the container (no standard way to signal "not found" otherwise).
class NotFoundException : public std::exception
{
    public :
        virtual const char *what() const throw()
        {
            return ("Number not found");
        }
};

// T = any container of ints (vector, list, deque...).
// "typename" tells the compiler T::iterator is a type, not a static member.
// std::find walks begin -> end; returns end() if nothing matched.
template <typename T>
typename T::iterator easyfind(T &container, int value)
{
    typename T::iterator it;
    it = std::find(container.begin(), container.end(), value);
    if (it == container.end())
        throw NotFoundException();
    return (it);
}

#endif