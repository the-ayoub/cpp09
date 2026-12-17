#include "BitcoinExchange.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_db = other._db;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

std::string BitcoinExchange::trim(const std::string &s)
{
	const std::string ws = " \t\r\n";
	std::string::size_type b = s.find_first_not_of(ws);
	if (b == std::string::npos)
		return "";
	std::string::size_type e = s.find_last_not_of(ws);
	return s.substr(b, e - b + 1);
}

bool BitcoinExchange::isValidDate(const std::string &date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (int i = 0; i < 10; ++i)
	{
		if (i == 4 || i == 7)
			continue;
		if (date[i] < '0' || date[i] > '9')
			return false;
	}
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());
	if (month < 1 || month > 12 || day < 1)
		return false;
	static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int max = days[month - 1];
	bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	if (month == 2 && leap)
		max = 29;
	return day <= max;
}

bool BitcoinExchange::parseNumber(const std::string &str, double &out)
{
	if (str.empty())
		return false;
	std::string::size_type i = 0;
	if (str[i] == '-' || str[i] == '+')
		++i;
	bool digits = false;
	bool dot = false;
	for (; i < str.size(); ++i)
	{
		if (str[i] >= '0' && str[i] <= '9')
			digits = true;
		else if (str[i] == '.' && !dot)
			dot = true;
		else
			return false;
	}
	if (!digits)
		return false;
	out = std::strtod(str.c_str(), NULL);
	return true;
}

bool BitcoinExchange::loadDatabase(const std::string &path)
{
	std::ifstream file(path.c_str());
	if (!file.is_open())
		return false;
	std::string line;
	std::getline(file, line);
	while (std::getline(file, line))
	{
		line = trim(line);
		if (line.empty())
			continue;
		std::string::size_type comma = line.find(',');
		if (comma == std::string::npos)
			continue;
		std::string date = trim(line.substr(0, comma));
		double rate;
		if (!isValidDate(date) || !parseNumber(trim(line.substr(comma + 1)), rate))
			continue;
		_db[date] = rate;
	}
	return true;
}

void BitcoinExchange::processLine(const std::string &rawLine) const
{
	std::string line = trim(rawLine);
	if (line.empty())
		return;

	std::string::size_type sep = line.find(" | ");
	if (sep == std::string::npos)
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	std::string date = trim(line.substr(0, sep));
	std::string valueStr = trim(line.substr(sep + 3));

	double value;
	if (!isValidDate(date) || !parseNumber(valueStr, value))
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	if (value < 0)
	{
		std::cout << "Error: not a positive number." << std::endl;
		return;
	}
	if (value > 1000)
	{
		std::cout << "Error: too large a number." << std::endl;
		return;
	}

	std::map<std::string, double>::const_iterator it = _db.upper_bound(date);
	if (it == _db.begin())
	{
		std::cout << "Error: no data available for or before " << date << "." << std::endl;
		return;
	}
	--it;
	std::cout << date << " => " << valueStr << " = " << value * it->second << std::endl;
}

bool BitcoinExchange::processInput(const std::string &path) const
{
	std::ifstream file(path.c_str());
	if (!file.is_open())
		return false;
	std::string line;
	bool first = true;
	while (std::getline(file, line))
	{
		if (first)
		{
			first = false;
			if (trim(line) == "date | value")
				continue;
		}
		processLine(line);
	}
	return true;
}