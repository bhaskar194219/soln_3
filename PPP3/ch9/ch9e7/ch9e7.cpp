/*
Modify the program from the previous exercise so that it replaces
don’t with do not, can’t with cannot, etc.; leaves hyphens within
words intact (so that we get “do not use the as−if rule ”); and converts
all characters to lowercase.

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

    //So, we will read char by char only, if it is  whitespace, same as last time, just print it, but if it is a whitespace, then 
    //putback the char and read a string, then check if it is don't, can't, won't, shouldn't, haven't, musn't, hadn't etc, if not, then normally solve


    std::cout << "Enter a string of characters, (Ctrl + Z + Enter to stop): \n";
    bool in_quote = false;
    char ch1;
    while (std::cin.get(ch1)) {
            if (isspace(ch1)) {
                std::cout << ch1;
                continue;
            }
            else {
                std::cin.unget();
                std::string s;
                std::cin >> s;
                str_lower(s);
                if (s == "don't") cout << "do not";
                else if (s == "can't") cout << "cannot";
                else if  (s == "won't") cout << "will not";
                else if (s == "shouldn't") cout << "should not";
                else if (s == "haven't") cout << "have not";
                else if (s == "musn't") cout << "must not";
                else if (s == "hadn't") cout << "had not";
                else {
                for (const char& ch: s) {
                    
                    if ( !(in_quote) && ispunctual(ch) && ch != '\"') std::cout << ' ';
                    else if (ch  == '\"') {
                    std::cout << (ch);

                    if (in_quote) {
                        in_quote = false;
                    }
                    else {in_quote = true;}
                                             }
                 else std::cout << (ch);

                }


                }
            }

        
        }

    return 0;
}


/*
Use the program from the previous exercise to make a sorted list of
words. Run the result on a multi-page text file, look at the result,
and see if you can improve the program to make a better list.

//did something else entirely

*/
/*
bool ispunctual (char ch) {
    if (ch == '.' || ch == ';' || ch == ',' || ch == '?' || ch == '-' || ch == '\'') return true;
    return false;
}

int main () {

    bool in_quote = false;
    char ch;

    std::ifstream ifs {"ch9random.txt"}; //Hardcoding, since it's not required to be interactive for this exercise
    if (!ifs) error("Can't open file");

    std::ofstream ofs {"ch9orandom.txt"};
    if (!ofs) error("Can't open file");

    while (ifs.get(ch)) {
       
            if ( !(in_quote) && ispunctual(ch) && ch != '\"') ofs << ' ';
            else if (ch  == '\"') {
                ofs << ch;

                if (in_quote) {
                    in_quote = false;
                }
                else {in_quote = true;}
            }
            else ofs << ch;
        
        }
    ofs.close();
    ifs.close();

    std::ifstream ifs2 {"ch9orandom.txt"};
    if (!ifs2) error("Can't open file");

    std::string s;
    std::vector<std::string> words;
    while(ifs2 >> s) {
        words.push_back(s);
    }

    std::sort(words.begin(), words.end());

    ifs2.close();

    std::ofstream ofs2 {"ch9sorted.txt"};
    if (!ofs2) error("Can't open file");

    for (int i = 0; i < words.size(); i++) {
        ofs2 << words.at(i) << ' ';
        if (i%10 == 0 && i != 0) ofs2 << '\n';
    }
    ofs2.close();
    

    return 0;
}
*/