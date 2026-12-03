/*

SKIPPING ex13-> GUI

Write a program (using the output from the previous exercise) to
answer questions such as: “How many occurrences of ship are there
in a file?” “Which word occurs most frequently?” “Which is the
longest word in the file?” “Which is the shortest?” “List all words
starting with s.” “List all four-letter words.”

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
#include <limits>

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
   std::ifstream ifs{"ch21e12text.txt"};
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
    std::ofstream ofs{"ch21e12_output.txt"};
    if (!ofs) error("Cannot open output file");

    for (const string& w : words) {
        ofs << w << ' ';
    }

    std::map<string,int> map_words; // keep (word,frequency) pairs

    for (const string& w: words) { 
    ++map_words[w]; 
    }

    vector<string> four_letter_words;
    vector<string> s_start_words;

    string max_freq, longest_word, shortest_word;
    int freq = -1, max_len = -1, min_len = std::numeric_limits<int>::max(); 
    for (const auto& p: map_words){
        if (p.second > freq)  {
            max_freq = p.first;
            freq = p.second;
        }
        if (p.first.size() > max_len) {
            max_len = p.first.size();
            longest_word = p.first;
        }
        if (p.first.size() < min_len) {
            min_len = p.first.size();
            shortest_word = p.first;
            //uh, this will be true for all single letters but ok
        }
        if (p.first.size() == 4) {
            four_letter_words.push_back(p.first);
        }
        if (p.first[0] == 's') {
            s_start_words.push_back(p.first);
        }
        
    }

    cout << "Max freq word: " << max_freq << "\nLongest word: " << longest_word << "\nShortest word: " << shortest_word << "\n";

    cout << "Words starting with s: \n";
    for (const string& s3: s_start_words) {
        cout << s3 << "\n";
    }

    cout << "4 letter words: \n";
    for(const string& s3: four_letter_words) {
        cout << s3 << '\n';
    }

    cout << "Occurrences of 'ship': " << map_words["ship"] << '\n';
    cout << "Success! Processed " << words.size() << " words.\n";

    return 0;
}