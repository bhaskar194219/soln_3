/*
Write a program that reads a text file and converts its input to all
lowercase, producing a new file.

*/

#include <cctype>
#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>

inline void error(const std::string& s) {
    throw std::runtime_error(s);
}

int main ()
try {
    std::ifstream my_inputstream {"read_file.txt"};
    if (!my_inputstream) error("Can't open file");

    std::ofstream my_outputstream{"write_file.txt"};
    if (!my_outputstream) error("Can't open file");

    char ch = 'a';
    
    for ( ; my_inputstream.get(ch); ) { //get won't skip whitespace
        my_outputstream << static_cast<char>(tolower(ch));
    }

    return 0;
}
catch (std::runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}

catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}