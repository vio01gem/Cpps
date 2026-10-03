#include "sed.hpp"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <filename> <s1> <s2>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::string s1 = argv[2];
    std::string s2 = argv[3];

    if (s1.empty() || s1 == s2) {
        std::cerr << "Invalid replacement strings." << std::endl;
        return 1;
    }

    std::ifstream infile(filename.c_str());
    if (!infile) {
        std::cerr << "Error: Can't open file " << filename << std::endl;
        return 1;
    }

    std::ofstream outfile((filename + ".replace").c_str());
    if (!outfile) {
        std::cerr << "Error: Can't create output file." << std::endl;
        return 1;
    }

    std::string content = read(infile);
    std::string replaced_content = replace(content, s1, s2);
    outfile << replaced_content;

    infile.close();
    outfile.close();

    std::cout << "File processed successfully: " << filename << ".replace" << std::endl;
    return 0;
}