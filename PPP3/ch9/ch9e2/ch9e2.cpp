/*
Write a program that given a file name and a word will output each
line that contains that word together with the line number. Hint:
getline().

*/

#include <iostream>
#include <stdexcept>
#include <string>
#include <ios>
#include <format>
#include <fstream>
#include <sstream>

int main () {
    std::string file_name;
    std::cout << "Enter file name: \n";
    std::cin >> file_name;
    std::ifstream ifs {file_name};
    if (!ifs) throw std::runtime_error("Bad input\n");
    std::cout << "Enter word: \n";
    std::string word;
    std::cin >> word;
    if (!std::cin) throw std::runtime_error("Bad input\n");
    int line_num = 1;
    //we will take a line, then uh, go through it using istringstream

    std::string line;

    for( ;std::getline(ifs, line); line_num++) {
        std::istringstream istr (line); //(), not {}
        for (std::string s; istr >> s; ) {
            if (s == word) {std::cout << "Line number: " << line_num << '\n' << line << '\n' ; break;}
        }

    }
    

return 0;
}