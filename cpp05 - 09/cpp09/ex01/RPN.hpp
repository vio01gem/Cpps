#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <list>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <cctype>

class RPN
{
    private:
        // RPN = numbers go on a stack, an operator pops 2 and pushes the result back.
        // long double -> big precision, and divisions like 1 / 2 keep their decimals.
        // std::stack is only a wrapper: by default it stores its data in a std::deque.
        // ex02 needs std::deque, and the subject says a container can't be reused
        // in the module -> we tell the stack to use a std::list underneath instead.
        std::stack<long double, std::list<long double> > container;

        bool isInt(const std::string &str);
        void push(int value);
        void pop();
        long double top() const;
        bool isEmpty() const;
        size_t size() const;

        // The 4 operators the subject asks for: + - * /
        void add();
        void subtract();
        void multiply();
        void divide();

    public:
        RPN();
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        ~RPN();

        size_t getResultSize() const;
        long double getResult() const;
        void evaluate(const std::string &argument);
};

#endif
