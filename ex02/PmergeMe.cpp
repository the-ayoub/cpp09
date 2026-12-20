#include "PmergeMe.hpp"

#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <time.h>

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _input(other._input) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
		_input = other._input;
	return *this;
}

PmergeMe::~PmergeMe() {}


int PmergeMe::parsePositive(const std::string &token)
{
	long value = 0;
	for (std::size_t i = 0; i < token.size(); ++i)
	{
		if (token[i] < '0' || token[i] > '9')
			throw std::runtime_error("Error");
		int digit = token[i] - '0';
		if (value > (INT_MAX - digit) / 10)
			throw std::runtime_error("Error");
		value = value * 10 + digit;
	}
	if (value == 0)
		throw std::runtime_error("Error");
	return static_cast<int>(value);
}

void PmergeMe::parseArguments(int argc, char **argv)
{
	_input.clear();
	for (int i = 1; i < argc; ++i)
	{
		std::istringstream iss(argv[i]);
		std::string token;
		while (iss >> token)
			_input.push_back(parsePositive(token));
	}
	if (_input.empty())
		throw std::runtime_error("Error");
}

double PmergeMe::nowInMicroseconds()
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return static_cast<double>(ts.tv_sec) * 1e6 + static_cast<double>(ts.tv_nsec) / 1e3;
}


void PmergeMe::run(int argc, char **argv)
{
	parseArguments(argc, argv);

	std::cout << "Before:";
	for (std::size_t i = 0; i < _input.size(); ++i)
		std::cout << " " << _input[i];
	std::cout << std::endl;

	double start = nowInMicroseconds();
	std::vector<Elem> vec;
	for (std::size_t i = 0; i < _input.size(); ++i)
		vec.push_back(Elem(_input[i], 0));
	sortVector(vec);
	const double vecTime = nowInMicroseconds() - start;

	start = nowInMicroseconds();
	std::deque<Elem> deq;
	for (std::size_t i = 0; i < _input.size(); ++i)
		deq.push_back(Elem(_input[i], 0));
	sortDeque(deq);
	const double deqTime = nowInMicroseconds() - start;

	std::cout << "After: ";
	for (std::size_t i = 0; i < vec.size(); ++i)
		std::cout << " " << vec[i].first;
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _input.size()
			  << " elements with std::vector : " << vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _input.size()
			  << " elements with std::deque  : " << deqTime << " us" << std::endl;
}


void PmergeMe::sortVector(std::vector<Elem> &elems)
{
	const std::size_t n = elems.size();
	if (n < 2)
		return;

	std::vector<Link> links;
	links.reserve(n / 2);
	for (std::size_t i = 0; i + 1 < n; i += 2)
	{
		if (elems[i].first < elems[i + 1].first)
			links.push_back(Link(elems[i + 1], elems[i]));
		else
			links.push_back(Link(elems[i], elems[i + 1]));
	}
	const bool hasStraggler = (n % 2 != 0);

	std::vector<Elem> bigs;
	bigs.reserve(links.size());
	for (std::size_t i = 0; i < links.size(); ++i)
		bigs.push_back(Elem(links[i].first.first, static_cast<int>(i)));
	sortVector(bigs);

	std::vector<Elem> chain;
	std::vector<Elem> pend;
	chain.reserve(n);
	chain.push_back(links[bigs[0].second].second);
	for (std::size_t i = 0; i < bigs.size(); ++i)
		chain.push_back(links[bigs[i].second].first);
	for (std::size_t i = 1; i < bigs.size(); ++i)
		pend.push_back(links[bigs[i].second].second);
	if (hasStraggler)
		pend.push_back(elems[n - 1]);

	const std::size_t total = pend.size() + 1;
	std::size_t prev = 1;
	std::size_t curr = 3; 
	while (prev < total)
	{
		const std::size_t upper = std::min(curr, total);
		const std::size_t bound = curr + prev - 1;
		for (std::size_t i = upper; i > prev; --i)
		{
			const Elem &b = pend[i - 2];
			std::size_t lo = 0;
			std::size_t hi = std::min(chain.size(), bound);
			while (lo < hi)
			{
				const std::size_t mid = lo + (hi - lo) / 2;
				if (chain[mid].first < b.first)
					lo = mid + 1;
				else
					hi = mid;
			}
			chain.insert(chain.begin() + lo, b);
		}
		const std::size_t next = curr + 2 * prev;
		prev = curr;
		curr = next;
	}
	elems = chain;
}


void PmergeMe::sortDeque(std::deque<Elem> &elems)
{
	const std::size_t n = elems.size();
	if (n < 2)
		return;

	std::deque<Link> links;
	for (std::size_t i = 0; i + 1 < n; i += 2)
	{
		if (elems[i].first < elems[i + 1].first)
			links.push_back(Link(elems[i + 1], elems[i]));
		else
			links.push_back(Link(elems[i], elems[i + 1]));
	}
	const bool hasStraggler = (n % 2 != 0);

	std::deque<Elem> bigs;
	for (std::size_t i = 0; i < links.size(); ++i)
		bigs.push_back(Elem(links[i].first.first, static_cast<int>(i)));
	sortDeque(bigs);

	std::deque<Elem> chain;
	std::deque<Elem> pend;
	chain.push_back(links[bigs[0].second].second);
	for (std::size_t i = 0; i < bigs.size(); ++i)
		chain.push_back(links[bigs[i].second].first);
	for (std::size_t i = 1; i < bigs.size(); ++i)
		pend.push_back(links[bigs[i].second].second);
	if (hasStraggler)
		pend.push_back(elems[n - 1]);

	const std::size_t total = pend.size() + 1;
	std::size_t prev = 1;
	std::size_t curr = 3;
	while (prev < total)
	{
		const std::size_t upper = std::min(curr, total);
		const std::size_t bound = curr + prev - 1;
		for (std::size_t i = upper; i > prev; --i)
		{
			const Elem &b = pend[i - 2];
			std::size_t lo = 0;
			std::size_t hi = std::min(chain.size(), bound);
			while (lo < hi)
			{
				const std::size_t mid = lo + (hi - lo) / 2;
				if (chain[mid].first < b.first)
					lo = mid + 1;
				else
					hi = mid;
			}
			chain.insert(chain.begin() + lo, b);
		}
		const std::size_t next = curr + 2 * prev;
		prev = curr;
		curr = next;
	}
	elems = chain;
}