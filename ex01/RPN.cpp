#include "RPN.hpp"

#include <sstream>
#include <stdexcept>

RPN::RPN() {}

RPN::RPN(const RPN &other) : _stack(other._stack) {}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_stack = other._stack;
	return *this;
}

RPN::~RPN() {}

void RPN::applyOperator(char op)
{
	if (_stack.size() < 2)
		throw std::runtime_error("Error");
    
	long b = _stack.top();
	_stack.pop();
	long a = _stack.top();
	_stack.pop();

	switch (op)
	{
	case '+':
		_stack.push(a + b);
		break;
	case '-':
		_stack.push(a - b);
		break;
	case '*':
		_stack.push(a * b);
		break;
	case '/':
		if (b == 0)
			throw std::runtime_error("Error");
		_stack.push(a / b);
		break;
	}
}

long RPN::evaluate(const std::string &expression)
{
	while (!_stack.empty())
		_stack.pop();

	std::istringstream iss(expression);
	std::string token;
	while (iss >> token)
	{
		if (token.size() != 1)
			throw std::runtime_error("Error");
		char c = token[0];
		if (c >= '0' && c <= '9')
			_stack.push(c - '0');
		else if (c == '+' || c == '-' || c == '*' || c == '/')
			applyOperator(c);
		else
			throw std::runtime_error("Error");
	}

	if (_stack.size() != 1)
		throw std::runtime_error("Error");
	return _stack.top();
}