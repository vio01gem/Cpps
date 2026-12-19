#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <algorithm>
#include <exception>
#include <iterator>

class Span
{
    private:
        unsigned int max_size;          // N given in constructor, never exceeded
        std::vector<int> numbers;       // STL does the memory, no new/delete needed
    public:
        Span();
        Span(unsigned int n);
        Span(const Span &other);
        Span &operator=(const Span &other);
        ~Span();

        void addNumber(int number);
        unsigned int shortestSpan();
        unsigned int longestSpan();

        class SpanFullException : public std::exception
        {
            public:
                virtual const char *what() const throw();
        };

        class NotEnoughNumbersException : public std::exception
        {
            public:
                virtual const char *what() const throw();
        };
        
        // Add a whole range at once (any iterator type). Template -> body must stay in the header.
        // Checks size first so we never add half the range and then throw.
        template <typename T>
        void addNumber(T begin, T end)
        {
            if (numbers.size() + std::distance(begin, end) > max_size)
                throw SpanFullException();
            numbers.insert(numbers.end(), begin, end);
        }
};

#endif