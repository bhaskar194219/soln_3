/*
Write a program that takes two files containing sorted whitespaceseparated
words and merges them, preserving order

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

//M1 merge them both into a single vector then sort, but that isn't very efficient

int main () 
try {
    string file1, file2, output;

    cout << "\nEnter name the 2 files to be concatenated: \n";

    cin >> file1;
       if (!cin) error("Bad input");
    cin >> file2;
        if (!cin) error("Bad input");

    cout << "\nEnter name of output file: \n";

    cin >> output;
       if (!cin) error("Bad input");

    std::ofstream ofs {output};
        if (!ofs) error("Can't open output file");
    
    /*
    Efficient way:
    Read the first word from File 1 (apple) and the first word from File 2 (apricot).

    Compare them. apple comes first alphabetically, so write apple to your output file.

    Because File 1 "won", you draw the next word from File 1 (banana).

    You do not touch File 2! You still compare against apricot.

    Compare banana and apricot. apricot wins. Write it to the file, and draw the next word from File 2.

    Continue this "tug-of-war" until one of the files runs completely out of words.

    Once one file is empty, just dump the rest of the other file into your output.
    */

    std::ifstream ifs {file1};
        if (!ifs) error("Can't open input file1");

    std::ifstream ifs2 {file2};
        if (!ifs2) error("Can't open input file2");

    //YES, we can have 2 ifstreams open at once!
    

    
/*
read first word from file1
read first word from file2

while (both still have words)
{
    if (s1 <= s2)
    {
        output s1
        read next s1
    }
    else
    {
        output s2
        read next s2
    }
}

output remaining words from whichever file isn't finished
*/
string s1, s2;
bool more1 = bool(ifs >> s1);
bool more2 = bool(ifs2 >> s2);

if (!more1 && !more2)
    return 0;
    
    while (more1 && more2) {
        if (s1 <= s2) {
            ofs << s1 << '\n';
            more1 = bool(ifs >> s1);
        }
        else {
            ofs << s2 << '\n';
            more2 = bool(ifs2 >> s2);
        }
    }    
    
    if (!more1) {
    ofs << s2 << '\n';
    while (ifs2 >> s2)
        ofs << s2 << '\n';
    }
    else {
        ofs << s1 << '\n';
        while (ifs >> s1)
         ofs << s1 << '\n';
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

