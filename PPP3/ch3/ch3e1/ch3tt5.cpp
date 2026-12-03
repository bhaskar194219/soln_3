/*
Write a program that “bleeps” out words that you don’t like; that is,
you read in words using cin and print them again on cout. If a word is
among a few you have defined, you write out BLEEP instead of that
word. Start with one “disliked word” such as
string disliked = "Broccoli";
When that works, add a few more

*/

#include <iostream>
#include <string>
#include <vector>

int main () {
    std :: vector <std::string> disliked_words = {"brocolli", "obscure", "allocator"};

    std :: cout << "Enter words: ";

    for (std::string words; std::cin >> words; ) { //press Ctrl + Z + Enter to exit
        for (std :: string x : disliked_words) {
            if (x == words) words = "BLEEP";
        }
        std :: cout << words <<'\n';
    }\



return 0;
}