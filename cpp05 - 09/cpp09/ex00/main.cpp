#include "BitcoinExchange.hpp"

// Usage: ./btc input.txt
// data.csv (the bitcoin price database) must be in the same folder.
int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cerr << "Error: could not open file." << std::endl;
        std::cerr << "Usage: ./btc input.txt" << std::endl;
        return 1;
    }
    // Only fatal errors land here (missing file, bad header).
    // Bad lines inside input.txt are reported one by one and don't stop the program.
    try
    {
        BitcoinExchange btc;
        btc.loadData("data.csv");
        btc.processInputFile(av[1]);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
