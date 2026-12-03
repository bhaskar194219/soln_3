#include <iostream>
#include <string>

int main () {
    
//Considers punctuation to be part of the word

std :: string current, previous;
int word_count = 0;

std:: cout << "Enter a stream of words, press Ctrl + Z + Enter to stop\n";
while (std:: cin >> current) {
    if (current == previous) {
        std :: cout << "Repeated word: \"" <<current << "\" at word number " <<word_count << "\n";
 }
previous = current;
word_count++;
}

return 0;
}