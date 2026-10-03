#ifndef SED_HPP
#define SED_HPP

#include <iostream>
#include <string>
#include <fstream>

std::string read(std::ifstream &file);
std::string replace(std::string content, const std::string &s1, const std::string &s2);

#endif