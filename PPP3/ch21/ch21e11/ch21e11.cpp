/*
Q9 and Q10 -> GUI, will do after doing ch10-14

Write a program to “clean up” a text file for use in a word query
program; that is, replace punctuation with whitespace, put words
into lowercase, replace don’t with do not (etc.), and remove plurals
(e.g., ships becomes ship). Don’t be too ambitious. For example, it
is hard to determine plurals in general, so just remove an s if you
find both ship and ships. Use that program on a real-world text file
with at least 5000 words (e.g., a research paper).
*/


#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <concepts>
#include <algorithm>
#include <iterator>
#include <list>
#include <fstream>
#include <cctype>
#include <map>
#include <set>

using std::set;
using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

void to_lower(string& word) {
    for (char& ch: word) {
        ch = tolower(ch);
    }
}


int main () {
   std::ifstream ifs{"ch21e11text.txt"};
    if (!ifs) error("Cannot open input file");

    vector<string> words;
    string current_word = "";

    // STEP 1: Read, Clean, and Expand Contractions
    for (char ch; ifs.get(ch); ) {
        ch = tolower(ch);
        
        // Build the word using letters and apostrophes
        if (isalpha(ch) || ch == '\'') {
            current_word += ch; 
        } 
        // When we hit a space or punctuation, the word is finished
        else {
            if (!current_word.empty()) {
                if (current_word == "don't") {
                    words.push_back("do");
                    words.push_back("not");
                } else if (current_word == "can't") {
                    words.push_back("can");
                    words.push_back("not");
                } else if (current_word == "won't") {
                    words.push_back("will");
                    words.push_back("not");
                } else if (current_word == "didn't") {
                    words.push_back("did");
                    words.push_back("not");
                } else {
                    words.push_back(current_word);
                }
                current_word = ""; // Reset buffer for the next word
            }
        }
    }
    // Catch the very last word if the file doesn't end with a space
    if (!current_word.empty()) words.push_back(current_word);


    // STEP 2: Handle Plurals (e.g., ships -> ship)
    // Create a dictionary of all unique words used in the file
    set<string> dictionary(words.begin(), words.end());

    for (string& w : words) {
        // If the word ends in 's' and is longer than 1 character (to avoid standalone 's')
        if (w.length() > 1 && w.back() == 's') {
            string singular = w.substr(0, w.length() - 1);
            
            // Check the dictionary: does the singular version also exist in this file?
            if (dictionary.find(singular) != dictionary.end()) {
                w = singular; // Both exist, so overwrite the plural with the singular!
            }
        }
    }


    // STEP 3: Write to Output File
    std::ofstream ofs{"ch21e11_output.txt"};
    if (!ofs) error("Cannot open output file");

    for (const string& w : words) {
        ofs << w << ' ';
    }

    cout << "Success! Processed " << words.size() << " words.\n";

    return 0;
}