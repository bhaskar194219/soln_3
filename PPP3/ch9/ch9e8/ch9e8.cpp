/*
Use the program from the previous exercise to make a sorted list of
words. Run the result on a multi-page text file, look at the result,
and see if you can improve the program to make a better list.

*/


#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>
#include <cctype>
#include <vector>
#include <algorithm>

using std::cout;

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

void str_lower (std::string& s) {
    for(char &ch: s) {
        ch = tolower(ch);
    }
}

bool ispunctual (char ch) {
    if (ch == '.' || ch == ';' || ch == ',' || ch == '?' || ch == '-' || ch == '\'') return true;
    return false;
}

int main () {

    bool in_quote = false;
    char ch1;

    std::ifstream ifs {"ch9e8random.txt"};
    if (!ifs) error("Can't open input file");

    std::ofstream ofs {"ch9e8orandom.txt"};
    if (!ofs) error("Can't open output file");

    while (ifs.get(ch1)) {
            if (isspace(ch1)) {
                ofs << ch1;
                continue;
            }
            else {
                ifs.unget();
                std::string s;
                ifs >> s;
                str_lower(s);
                if (s == "don't") ofs << "do not";
                else if (s == "can't") ofs << "cannot";
                else if  (s == "won't") ofs << "will not";
                else if (s == "shouldn't") ofs << "should not";
                else if (s == "haven't") ofs << "have not";
                else if (s == "musn't") ofs << "must not";
                else if (s == "hadn't") ofs << "had not";
                else {
                for (const char& ch: s) {
                    
                    if ( !(in_quote) && ispunctual(ch) && ch != '\"') ofs << ' ';
                    else if (ch  == '\"') {
                    ofs << (ch);

                    if (in_quote) {
                        in_quote = false;
                    }
                    else {in_quote = true;}
                                             }
                 else ofs << (ch);

                }


                }
            }

        
        }
    
    ifs.close();
    ofs.close();

    
    std::ifstream ifs2 {"ch9e8orandom.txt"};
    if (!ifs2) error("Can't open input file");

    std::string s;
    std::vector<std::string> words;
    while(ifs2 >> s) {
        words.push_back(s);
    }

    std::sort(words.begin(), words.end());

    ifs2.close();

    std::ofstream ofs2 {"ch9e8sorted.txt"};
    if (!ofs2) error("Can't open ouput file");

    for (int i = 0; i < words.size(); i++) {
        ofs2 << words.at(i) << ' ';
        if (i%10 == 0 && i != 0) ofs2 << '\n';
    }
    ofs2.close();
    



    return 0;
}