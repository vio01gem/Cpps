#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN &other) : container(other.container) {}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
        container = other.container;
    return *this;
}

RPN::~RPN() {}

// Small wrappers around std::stack.
void RPN::push(int value)
{
    container.push(value);
}

void RPN::pop()
{
    container.pop();
}

long double RPN::top() const
{
    return container.top();
}

bool RPN::isEmpty() const
{
    return container.empty();
}

size_t RPN::size() const
{
    return container.size();
}

// Every operator works the same way:
//   1. need at least 2 numbers, otherwise the expression is wrong ("1 +")
//   2. pop rhs FIRST (it's on top), then lhs
//   3. push lhs OP rhs back
// Order matters for - and / :  "5 3 -"  ->  lhs = 5, rhs = 3  ->  5 - 3 = 2
void RPN::add()
{
    if (container.size() < 2)
        throw std::runtime_error("Error: not enough values in the stack");
    long double rhs = container.top();
    container.pop();
    long double lhs = container.top();
    container.pop();
    container.push(lhs + rhs);
}

void RPN::subtract()
{
    if (container.size() < 2)
        throw std::runtime_error("Error: not enough values in the stack");
    long double rhs = container.top();
    container.pop();
    long double lhs = container.top();
    container.pop();
    container.push(lhs - rhs);
}

void RPN::multiply()
{
    if (container.size() < 2)
        throw std::runtime_error("Error: not enough values in the stack");
    long double rhs = container.top();
    container.pop();
    long double lhs = container.top();
    container.pop();
    container.push(lhs * rhs);
}

void RPN::divide()
{
    if (container.size() < 2)
        throw std::runtime_error("Error: not enough values in the stack");
    long double rhs = container.top();
    container.pop();
    long double lhs = container.top();
    container.pop();
    if (rhs == 0)
        throw std::runtime_error("Error: division by zero");
    container.push(lhs / rhs);
}

// True only if the whole token is digits.
// strtol stops at the first non-digit -> if "end" is not '\0', there was junk ("3a").
// First char must be a digit -> "-3" and "+3" are refused (subject: numbers < 10, no signs).
bool RPN::isInt(const std::string &str)
{
    if (str.empty() || !std::isdigit(str[0]))
        return false;
    char *end;
    std::strtol(str.c_str(), &end, 10);
    if (*end != '\0')
        return false;
    return true;
}

size_t RPN::getResultSize() const
{
    return container.size();
}

// A correct expression leaves exactly ONE number on the stack: the result.
// More than one ("1 2 3 +") -> numbers were never used -> error.
long double RPN::getResult() const
{
    if (container.size() != 1)
        throw std::runtime_error("Error: The user input has too many values.");
    return container.top();
}

// Reads the expression token by token (>> splits on spaces).
// operator -> calculate now, number (0-9) -> push, anything else -> error.
// Trace "3 4 + 2 *":  [3] -> [3 4] -> + -> [7] -> [7 2] -> * -> [14]
void RPN::evaluate(const std::string &argument)
{
    std::istringstream iss(argument);
    std::string token;
    while (iss >> token)
    {
        if (token == "+")
            add();
        else if (token == "-")
            subtract();
        else if (token == "*")
            multiply();
        else if (token == "/")
            divide();
        else if (isInt(token))
        {
            long double value;
            std::stringstream ss(token);
            ss >> value;
            if (value < 0 || value > 9)     // subject: numbers are always < 10
                throw std::runtime_error("Error: invalid token " + token);
            push(value);
        }
        else
            throw std::runtime_error("Error: invalid token " + token);
    }
}
