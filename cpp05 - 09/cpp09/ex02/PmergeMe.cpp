#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : vec(other.vec), deq(other.deq) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        vec = other.vec;
        deq = other.deq;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

// Only CHECKS the arguments, nothing is stored here.
// Storing happens in sortAndDisplay, inside the timer: the subject wants the time of
// "the sorting part AND the data management part" (= filling the container).
// strtol -> long, so a number bigger than INT_MAX doesn't overflow before we check it.
// First char must be a digit -> refuses "", " 5", "-1", "+5".
// *end != '\0' -> junk after the number ("12a").
void PmergeMe::processInput(int ac, char **av)
{
    if (ac < 2)
        throw std::runtime_error("Usage: ./PmergeMe <positive integers>\n Example: ./PmergeMe 3 5 9 7 1 ...");
    for (int i = 1; i < ac; ++i)
    {
        char *end;
        long value = std::strtol(av[i], &end, 10);
        if (!std::isdigit(av[i][0]) || *end != '\0' || value > INT_MAX)
            throw std::runtime_error("Error: Invalid Input. Must be positive integers are allowed and within the range of int.\n(int max: 2147483647).");
    }
}

// Prints the 4 lines the subject asks for: Before / After / time vector / time deque.
// Each timer covers: putting the numbers in the container + sorting it.
// clock() = CPU ticks -> / CLOCKS_PER_SEC = seconds -> * 1000000 = microseconds (us).
void PmergeMe::sortAndDisplay(int ac, char **av)
{
    std::cout << "Before: ";
    for (int i = 1; i < ac; ++i)
        std::cout << std::strtol(av[i], NULL, 10) << " ";
    std::cout << std::endl;

    // --- vector: fill + sort ---
    clock_t vecStart = clock();
    vec.clear();
    for (int i = 1; i < ac; ++i)
        vec.push_back(static_cast<int>(std::strtol(av[i], NULL, 10)));
    FordJohnsonSortVec(vec);
    clock_t vecEnd = clock();
    double vecTime = double(vecEnd - vecStart) / CLOCKS_PER_SEC * 1000000;

    // --- deque: fill + sort ---
    clock_t deqStart = clock();
    deq.clear();
    for (int i = 1; i < ac; ++i)
        deq.push_back(static_cast<int>(std::strtol(av[i], NULL, 10)));
    FordJohnsonSortDeq(deq);
    clock_t deqEnd = clock();
    double deqTime = double(deqEnd - deqStart) / CLOCKS_PER_SEC * 1000000;

    std::cout << "After: ";
    for (std::vector<int>::iterator it = vec.begin(); it != vec.end(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;
    std::cout << "Time to process a range of " << vec.size() << " elements with std::vector : " << vecTime << " us" << std::endl;
    std::cout << "Time to process a range of " << deq.size() << " elements with std::deque : " << deqTime << " us" << std::endl;
}

/* ===================================================================== */
/*                            VECTOR VERSION                             */
/* ===================================================================== */

// After the big numbers are sorted, the pairs are still in the OLD order.
// This puts the pairs in the same order as mainChain, so sortedPairs[i] belongs to mainChain[i].
// "used" -> if two pairs have the same big number (duplicates), each pair is taken only once.
void PmergeMe::createSortedPairsVec(const std::vector<std::pair<int, int> > &pairs, const std::vector<int> &mainChain,
                                    std::vector<std::pair<int, int> > &sortedPairs)
{
    std::vector<char> used(pairs.size(), 0);
    sortedPairs.clear();
    sortedPairs.reserve(pairs.size());
    for (size_t i = 0; i < mainChain.size(); ++i)
    {
        int leader = mainChain[i];
        for (size_t j = 0; j < pairs.size(); ++j)
        {
            if (!used[j] && pairs[j].second == leader)
            {
                sortedPairs.push_back(pairs[j]);
                used[j] = 1;
                break;
            }
        }
    }
}

// Binary search for where to insert a small number b.
// We know b < its partner a, so we only search from begin() up to a, not the whole chain.
// This is the trick that saves comparisons in Ford-Johnson.
std::vector<int>::iterator PmergeMe::boundByPartnerVec(std::vector<int> &mainChain, std::vector<int>::iterator partner, int element)
{
    return std::lower_bound(mainChain.begin(), partner, element);
}

// Jacobsthal numbers: 0, 1, 1, 3, 5, 11, 21, 43 ...   (next = previous + 2 * the one before)
// They decide the ORDER we insert the small numbers in.
// Inserting in this order keeps each binary search on a range of size 2^k - 1 = fewest comparisons.
std::vector<size_t> PmergeMe::generateJacobsSeqVec(size_t size)
{
    std::vector<size_t> jacobseq;

    size_t a = 0, b = 1;
    jacobseq.push_back(a);
    if (size > 0)
        jacobseq.push_back(b);
    while (jacobseq.back() < size)
    {
        size_t next = b + 2 * a;
        if (next > size)
            break;
        jacobseq.push_back(next);
        a = b;
        b = next;
    }
    return jacobseq;
}

// Ford-Johnson, step by step:
//   1. Make pairs, each pair ordered as (small, big). Odd count -> last number waits aside ("blackSheep").
//   2. Sort the BIG numbers by calling this same function on them (recursion) -> mainChain.
//   3. Put the pairs in mainChain's order.
//   4. Insert the first small number (it's smaller than the smallest big number).
//   5. Insert the other small numbers in Jacobsthal order, binary search up to their partner.
//   6. Insert the blackSheep last.
//
// Example 5 2 8 1 9:
//   pairs (2,5) (1,8)   blackSheep = 9
//   big sorted   -> [5 8]
//   insert 2     -> [2 5 8]
//   insert 1     -> [1 2 5 8]
//   insert 9     -> [1 2 5 8 9]
void PmergeMe::FordJohnsonSortVec(std::vector<int> &arr)
{
    std::vector<int> vec = arr;
    size_t n = vec.size();
    size_t numberOfPairs = n / 2;
    bool hasBlackSheep = (vec.size() % 2 != 0);
    int blackSheep = -1;
    if (hasBlackSheep)
        blackSheep = vec.back();

    if (vec.size() <= 1)        // stops the recursion
        return;

    // 1. pairs: first = small, second = big
    std::vector<std::pair<int, int> > pairs;
    for (size_t i = 0; i < numberOfPairs * 2; i += 2)
    {
        if (vec[i] < vec[i + 1])
            pairs.push_back(std::make_pair(vec[i], vec[i + 1]));
        else
            pairs.push_back(std::make_pair(vec[i + 1], vec[i]));
    }

    // 2. sort the big ones recursively
    std::vector<int> largeElements;
    for (size_t i = 0; i < pairs.size(); ++i)
        largeElements.push_back(pairs[i].second);
    FordJohnsonSortVec(largeElements);
    std::vector<int> mainChain = largeElements;

    // 3. pairs in mainChain order
    std::vector<std::pair<int, int> > sortedPairs;
    createSortedPairsVec(pairs, mainChain, sortedPairs);

    // 4. first small one
    if (!sortedPairs.empty())
    {
        int B0 = sortedPairs[0].first;
        int A0 = sortedPairs[0].second;
        std::vector<int>::iterator posA0 = std::lower_bound(mainChain.begin(), mainChain.end(), A0);
        std::vector<int>::iterator posB0 = boundByPartnerVec(mainChain, posA0, B0);
        mainChain.insert(posB0, B0);
    }

    // 5a. insertion order from Jacobsthal: for each group, go from the Jacobsthal number DOWN
    //     to the previous one. e.g. 3 2, then 5 4, then 11 10 9 8 7 6 ...
    std::vector<size_t> jacobsSeq = generateJacobsSeqVec(sortedPairs.size());
    std::vector<size_t> insertionOrder;
    for (size_t i = 1; i < jacobsSeq.size(); i++)
    {
        for (size_t j = jacobsSeq[i]; j > jacobsSeq[i - 1]; j--)
        {
            if (j < sortedPairs.size())
                insertionOrder.push_back(j);
        }
    }
    // 5b. the leftovers after the last Jacobsthal number, also backwards
    size_t last = jacobsSeq.empty() ? 0 : jacobsSeq.back();
    for (size_t j = sortedPairs.size() - 1; j > last; j--)
        insertionOrder.push_back(j);

    // 5c. insert each small one B, searching only up to its partner A
    for (size_t i = 0; i < insertionOrder.size(); ++i)
    {
        size_t idx = insertionOrder[i];
        int A = sortedPairs[idx].second;
        int B = sortedPairs[idx].first;
        std::vector<int>::iterator posA = std::lower_bound(mainChain.begin(), mainChain.end(), A);
        std::vector<int>::iterator posB = boundByPartnerVec(mainChain, posA, B);
        mainChain.insert(posB, B);
    }

    // 6. the odd one out has no partner -> search the whole chain
    if (hasBlackSheep)
    {
        std::vector<int>::iterator posToInsert = std::lower_bound(mainChain.begin(), mainChain.end(), blackSheep);
        mainChain.insert(posToInsert, blackSheep);
    }
    arr = mainChain;
}

/* ===================================================================== */
/*                  DEQUE VERSION (same steps as vector)                 */
/* ===================================================================== */

void PmergeMe::createSortedPairsDeq(const std::deque<std::pair<int, int> > &pairs, const std::deque<int> &mainChain,
                                    std::deque<std::pair<int, int> > &sortedPairs)
{
    std::deque<char> used(pairs.size(), 0);
    sortedPairs.clear();        // deque has no reserve(), that's the only difference here
    for (size_t i = 0; i < mainChain.size(); ++i)
    {
        int leader = mainChain[i];
        for (size_t j = 0; j < pairs.size(); ++j)
        {
            if (!used[j] && pairs[j].second == leader)
            {
                sortedPairs.push_back(pairs[j]);
                used[j] = 1;
                break;
            }
        }
    }
}

std::deque<int>::iterator PmergeMe::boundByPartnerDeq(std::deque<int> &mainChain, std::deque<int>::iterator partner, int element)
{
    return std::lower_bound(mainChain.begin(), partner, element);
}

std::deque<size_t> PmergeMe::generateJacobsSeqDeq(size_t size)
{
    std::deque<size_t> jacobseq;

    size_t a = 0, b = 1;
    jacobseq.push_back(a);
    if (size > 0)
        jacobseq.push_back(b);
    while (jacobseq.back() < size)
    {
        size_t next = b + 2 * a;
        if (next > size)
            break;
        jacobseq.push_back(next);
        a = b;
        b = next;
    }
    return jacobseq;
}

void PmergeMe::FordJohnsonSortDeq(std::deque<int> &arr)
{
    std::deque<int> vec = arr;
    size_t n = vec.size();
    size_t numberOfPairs = n / 2;
    bool hasBlackSheep = (vec.size() % 2 != 0);
    int blackSheep = -1;
    if (hasBlackSheep)
        blackSheep = vec.back();

    if (vec.size() <= 1)
        return;

    // 1. pairs
    std::deque<std::pair<int, int> > pairs;
    for (size_t i = 0; i < numberOfPairs * 2; i += 2)
    {
        if (vec[i] < vec[i + 1])
            pairs.push_back(std::make_pair(vec[i], vec[i + 1]));
        else
            pairs.push_back(std::make_pair(vec[i + 1], vec[i]));
    }

    // 2. sort the big ones recursively
    std::deque<int> largeElements;
    for (size_t i = 0; i < pairs.size(); ++i)
        largeElements.push_back(pairs[i].second);
    FordJohnsonSortDeq(largeElements);
    std::deque<int> mainChain = largeElements;

    // 3. pairs in mainChain order
    std::deque<std::pair<int, int> > sortedPairs;
    createSortedPairsDeq(pairs, mainChain, sortedPairs);

    // 4. first small one
    if (!sortedPairs.empty())
    {
        int B0 = sortedPairs[0].first;
        int A0 = sortedPairs[0].second;
        std::deque<int>::iterator posA0 = std::lower_bound(mainChain.begin(), mainChain.end(), A0);
        std::deque<int>::iterator posB0 = boundByPartnerDeq(mainChain, posA0, B0);
        mainChain.insert(posB0, B0);
    }

    // 5. Jacobsthal insertion order, then insert
    std::deque<size_t> jacobsSeq = generateJacobsSeqDeq(sortedPairs.size());
    std::deque<size_t> insertionOrder;
    for (size_t i = 1; i < jacobsSeq.size(); i++)
    {
        for (size_t j = jacobsSeq[i]; j > jacobsSeq[i - 1]; j--)
        {
            if (j < sortedPairs.size())
                insertionOrder.push_back(j);
        }
    }
    size_t last = jacobsSeq.empty() ? 0 : jacobsSeq.back();
    for (size_t j = sortedPairs.size() - 1; j > last; j--)
        insertionOrder.push_back(j);

    for (size_t i = 0; i < insertionOrder.size(); ++i)
    {
        size_t idx = insertionOrder[i];
        int A = sortedPairs[idx].second;
        int B = sortedPairs[idx].first;
        std::deque<int>::iterator posA = std::lower_bound(mainChain.begin(), mainChain.end(), A);
        std::deque<int>::iterator posB = boundByPartnerDeq(mainChain, posA, B);
        mainChain.insert(posB, B);
    }

    // 6. blackSheep last
    if (hasBlackSheep)
    {
        std::deque<int>::iterator posToInsert = std::lower_bound(mainChain.begin(), mainChain.end(), blackSheep);
        mainChain.insert(posToInsert, blackSheep);
    }
    arr = mainChain;
}
