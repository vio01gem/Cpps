#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <ctime>
#include <stdexcept>
#include <cstdlib>
#include <climits>
#include <cctype>

// Same Ford-Johnson (merge-insertion) sort written twice: once for vector, once for deque.
// Subject wants 2 containers -> we time both and compare.
class PmergeMe
{
    private:
        std::vector<int> vec;
        std::deque<int> deq;

        // --- vector version ---
        std::vector<size_t> generateJacobsSeqVec(size_t size);
        void FordJohnsonSortVec(std::vector<int> &arr);
        void createSortedPairsVec(const std::vector<std::pair<int, int> > &pairs, const std::vector<int> &mainChain,
                                  std::vector<std::pair<int, int> > &sortedPairs);
        std::vector<int>::iterator boundByPartnerVec(std::vector<int> &mainChain, std::vector<int>::iterator partner, int element);

        // --- deque version (same logic) ---
        std::deque<size_t> generateJacobsSeqDeq(size_t size);
        void FordJohnsonSortDeq(std::deque<int> &arr);
        void createSortedPairsDeq(const std::deque<std::pair<int, int> > &pairs, const std::deque<int> &mainChain,
                                  std::deque<std::pair<int, int> > &sortedPairs);
        std::deque<int>::iterator boundByPartnerDeq(std::deque<int> &mainChain, std::deque<int>::iterator partner, int element);

    public:
        PmergeMe();
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);
        ~PmergeMe();

        void processInput(int ac, char **av);    // only validates
        void sortAndDisplay(int ac, char **av);  // fills containers + sorts + prints, timed
};

#endif
