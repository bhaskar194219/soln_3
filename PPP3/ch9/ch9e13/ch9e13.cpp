/*
Write a program that reads a text file and writes out how many
characters of each character classification (§9.10.3) are in the file.

*/



#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>
#include <fstream>

using std::cout;

struct char_type {
    int isspace = 0;
    int isalpha = 0;
    int isdigit = 0;
    int isxdigit = 0;
    int isupper = 0;
    int islower = 0;
    int isalnum = 0;
    int iscntrl = 0;
    int ispunct = 0;
    int isprint = 0;
    int isgraph = 0;
};

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

void check_char (const char& c, char_type& stats) {
    if (isspace(c)) stats.isspace++;
    if (isalpha(c)) stats.isalpha++;
    if (isdigit(c)) stats.isdigit++;
    if (isxdigit(c)) stats.isxdigit++;
    if (isupper(c)) stats.isupper++;
    if (islower(c)) stats.islower++;
    if (isalnum(c)) stats.isalnum++;
    if (iscntrl(c)) stats.iscntrl++;
    if (ispunct(c)) stats.ispunct++;
    if (isprint(c)) stats.isprint++;
    if (isgraph(c)) stats.isgraph++;
}

int main () {

    std::cout << "Enter name of input file: \n";
    std::string iname;
    std::cin >> iname;
    if (!std::cin) error("Bad input");
    
    std::ifstream ifs {iname};
    if (!ifs) error("Can't open input file");
    
     char_type stats;
    for (char ch; ifs.get(ch);) {      
        check_char(ch, stats);      
        }
    
    cout << "\nThe input file contains the following: \n"
         << stats.isalnum << " alphanumeric characters\n"
         << stats.isalpha << " characters which are letters\n"
         << stats.iscntrl << " control characters\n"
         << stats.isdigit << " characters which are digits\n"
         << stats.isgraph << " characters which have a graphical representation\n"
         << stats.islower << " lowercase letters\n"
         << stats.isprint << " printable characters\n"
         << stats.ispunct << " punctuation characters\n"
         << stats.isspace << " whitespace characters\n"
         << stats.isupper << " uppercase letters\n"
         << stats.isxdigit << " hexadecimal digits\n"
     ;

    return 0;
}
