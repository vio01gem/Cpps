#ifndef WHATEVER_HPP
#define WHATEVER_HPP

/*
    Function templates = ONE recipe, the compiler writes a version for each type you use.

        ::swap(a, b)  with int          -> compiler creates swap<int>
        ::swap(c, d)  with std::string  -> compiler creates swap<std::string>

    Subject: templates must be written in the HEADER.
    Why? The compiler needs to SEE the full recipe at the moment you call it,
         to build the version for your type. A .cpp file would be too late.

    Rule for both a and b: same type T, and T must support < and >.
*/

// swap: exchanges the two values. Takes REFERENCES (&) so it changes the real variables, not copies.
template <typename T>
void	swap(T& a, T& b)
{
    T	tmp = a;

    a = b;
    b = tmp;
}

// min: the smallest one. If equal -> returns the SECOND (b), like the subject asks.
// "a < b" is false when they are equal -> we land on b.
template <typename T>
const T&	min(const T& a, const T& b)
{
    if (a < b)
        return a;
    return b;
}

// max: the greatest one. If equal -> returns the SECOND (b), like the subject asks.
// "a > b" is false when they are equal -> we land on b.
template <typename T>
const T&	max(const T& a, const T& b)
{
    if (a > b)
        return a;
    return b;
}

#endif
