/*
Write a program that accepts two file names and produces a new file
that is the contents of the first file followed by the contents of the
second; that is, the program concatenates the two files.

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <fstream>
#include <algorithm>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

int main () 
try {
    string file1, file2, output;

    cout << "\nEnter name the 2 files to be concatenated: \n";

    cin >> file1;
       if (!cin) error("Bad input");
    cin >> file2;
        if (!cin) error("Bad input");

    std::ifstream ifs {file1};
        if (!ifs) error("Can't open input file");

    cout << "\nEnter name of output file: \n";

    cin >> output;
       if (!cin) error("Bad input");

    std::ofstream ofs {output};
        if (!ofs) error("Can't open output file");
    
    for (char ch; ifs.get(ch); ) {
        ofs << ch;
    }

    ifs.close();

    std::ifstream ifs1 {file2};
        if (!ifs1) error("Can't open input file");

    for (char ch; ifs1.get(ch); ) {
        ofs << ch;
    }


    return 0;
}

catch (std::runtime_error& e) {
	std::cerr << "exception: " << e.what() << '\n';
	return 1;
}
catch (...) {
	std::cerr << "exception\n";
	return 2;
}