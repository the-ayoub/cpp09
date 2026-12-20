#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <cstddef>
#include <deque>
#include <string>
#include <utility>
#include <vector>

class PmergeMe
{
public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();
	void run(int argc, char **argv);

private:
	
	typedef std::pair<int, int> Elem;
	typedef std::pair<Elem, Elem> Link;

	std::vector<int> _input;

	void parseArguments(int argc, char **argv);
	static int parsePositive(const std::string &token);
	static double nowInMicroseconds();

	static void sortVector(std::vector<Elem> &elems);
	static void sortDeque(std::deque<Elem> &elems);
};

#endif