#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <stdexcept>

class BitcoinExchange
{
    private:
        // key = date "YYYY-MM-DD", value = exchange rate.
        // std::map keeps keys SORTED -> string dates in this format sort like real dates,
        // so lower_bound can find "the closest earlier date" for us.
        std::map<std::string, float> data;

        bool isValidDate(const std::string &date) const;
        bool isValidValue(const float &value) const;
        std::string trim(const std::string &str, const std::string &to_remove) const;
        float getExchangeRate(const std::string &date) const;

    public:
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();

        void loadData(const std::string &filename);                 // reads data.csv  (date,exchange_rate)
        void processInputFile(const std::string &filename) const;   // reads input.txt (date | value)
};

#endif
