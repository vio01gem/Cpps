#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : data(other.data) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        data = other.data;
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

// Format must be exactly YYYY-MM-DD, then check the date really exists.
// stringstream splits "2011-01-03" into 2011 '-' 1 '-' 3.
// year < 2009 -> before bitcoin existed (data.csv starts in 2009).
bool BitcoinExchange::isValidDate(const std::string &date) const
{
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    int year, month, day;
    char dash1, dash2;
    std::stringstream ss(date);
    ss >> year >> dash1 >> month >> dash2 >> day;
    if (ss.fail() || !ss.eof())     // fail = not numbers, !eof = leftover characters
        return false;
    if (year < 2009 || month < 1 || month > 12 || day < 1 || day > 31)
        return false;
    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
        return false;
    // February: 29 days only in a leap year (every 4 years, except 100s, except 400s).
    if (month == 2)
    {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (day > (isLeap ? 29 : 28))
            return false;
    }
    return true;
}

// Subject: value must be a float or positive int between 0 and 1000.
bool BitcoinExchange::isValidValue(const float &value) const
{
    return value >= 0 && value <= 1000;
}

// Removes spaces/tabs/'\r' from both ends ("\r" shows up in files saved on Windows).
std::string BitcoinExchange::trim(const std::string &str, const std::string &to_remove) const
{
    size_t first = str.find_first_not_of(to_remove);
    size_t last = str.find_last_not_of(to_remove);
    if (first == std::string::npos || last == std::string::npos)
        return "";
    return str.substr(first, last - first + 1);
}

// Fills the map from the database file (data.csv).
// Line 1 must be the header "date,exchange_rate". Broken lines are skipped silently:
// the database is trusted, only the user's input file gets error messages.
void BitcoinExchange::loadData(const std::string &filename)
{
    std::ifstream infile(filename.c_str());     // C++98: ifstream wants a const char*, not std::string
    if (!infile)
        throw std::runtime_error(filename + " should be in the directory");

    // --- header check ---
    std::string line;
    std::getline(infile, line);
    size_t pos = line.find(',');
    if (pos == std::string::npos)
        throw std::runtime_error("Invalid header in " + filename);
    std::string date = trim(line.substr(0, pos), " \t\r");
    std::string valueStr = trim(line.substr(pos + 1), " \t\r");
    if (date + "," + valueStr != "date,exchange_rate")
        throw std::runtime_error("Invalid header in " + filename);

    // --- every other line: "date,rate" ---
    while (std::getline(infile, line))
    {
        size_t commaPos = line.find(',');
        if (commaPos == std::string::npos)
            continue;
        std::string date = trim(line.substr(0, commaPos), " \t\r");
        std::string valueStr = trim(line.substr(commaPos + 1), " \t\r");
        std::stringstream ss(valueStr);
        float rate;
        ss >> rate;
        if (isValidDate(date) && !ss.fail() && ss.eof())
            data[date] = rate;
    }
    infile.close();
}

// Exact date in the map -> use it.
// Otherwise subject says: use the CLOSEST LOWER date (never the upper one).
// lower_bound = first key >= date -> one step back (--it) = the date just before.
// If lower_bound is already begin(), there is nothing earlier -> error.
float BitcoinExchange::getExchangeRate(const std::string &date) const
{
    std::map<std::string, float>::const_iterator it = data.find(date);
    if (it != data.end())
        return it->second;
    it = data.lower_bound(date);
    if (it == data.begin())
        throw std::runtime_error("No earlier date available");
    --it;
    return it->second;
}

// Reads the user's file line by line: "date | value".
// One bad line prints an error and we move on (continue), the program does NOT stop.
// Error check order: no pipe -> bad date -> value not a number -> negative / > 1000.
void BitcoinExchange::processInputFile(const std::string &filename) const
{
    std::ifstream infile(filename.c_str());
    if (!infile)
        throw std::runtime_error("could not open file.");     // same message as the subject example

    // --- header check: must be "date | value" ---
    std::string line;
    std::getline(infile, line);
    size_t pos = line.find('|');
    if (pos == std::string::npos)
        throw std::runtime_error("Invalid header in " + filename);
    std::string date = trim(line.substr(0, pos), " \t\r");
    std::string valueStr = trim(line.substr(pos + 1), " \t\r");
    if (date + " | " + valueStr != "date | value")
        throw std::runtime_error("Invalid header in " + filename);

    while (std::getline(infile, line))
    {
        size_t pipePos = line.find('|');
        if (pipePos == std::string::npos)
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = trim(line.substr(0, pipePos), " \t\r");
        std::string valueStr = trim(line.substr(pipePos + 1), " \t\r");

        std::stringstream ss(valueStr);
        float value;
        ss >> value;
        if (!isValidDate(date))
        {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }
        if (ss.fail() || !ss.eof())     // "abc" or "12abc" -> not a clean number
        {
            std::cerr << "Error: bad input => " << valueStr << std::endl;
            continue;
        }
        if (!isValidValue(value))
        {
            if (value < 0)
                std::cerr << "Error: not a positive number." << std::endl;
            else
                std::cerr << "Error: too large a number." << std::endl;
            continue;
        }
        // Valid line -> value * rate of that day (or the closest earlier day).
        try
        {
            float rate = getExchangeRate(date);
            std::cout << date << " => " << value << " = " << value * rate << std::endl;
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    infile.close();
}
