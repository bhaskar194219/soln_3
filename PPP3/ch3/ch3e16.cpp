/*
Write a program that finds the min, max, and mode of a sequence of
strings.

*/

#include <iostream>
#include <string>
#include <vector>
#include <limits>

int is_seen (const std :: string &k, const std :: vector <std::string> &numbers ) {
int i = 0;
    for ( ; i < numbers.size(); i++) {
        if (numbers[i] == k) return i;
    }
return -1;
}

int main () {
std :: string word;
std :: vector <std::string> sentence;
std :: vector <int> copy;

std :: cout << "\nEnter a sequence of words\n";

std :: string max , min;

for ( ; std :: cin >> word; ) {
    if (sentence.size() == 0) {
        max = word;
        min = word;
    }
    else {
    if (word > max) max = word;
    if (word < min) min = word;}

    int check = is_seen(word, sentence);
    if (check == -1) 
        {sentence.push_back(word); 
        copy.push_back(1);
        } 
    else { 
        int position = check;
        copy[position]++;

     } 

}

int max_position;
int maxx = std::numeric_limits<double>::lowest();
if (sentence.size() == 0) return -1;

for (int i = 0; i < copy.size(); i++) {
    if (copy[i] > maxx) { maxx = copy[i]; max_position = i; }
    
}
int num = -1;
for ( int k : copy) {
    if (k>1) {
        num = k;
        break;
     }
}
if ( num == -1) {
    std :: cout << "Max: " << max << '\n'
                << "Min: " << min << '\n'
                << "Unique words, no mode\n";
    return 0;
}

 std :: cout << "Max: " << max << '\n'
             << "Min: " << min << '\n'
             << "The mode is " << sentence[max_position] << '\n'

 ;



return 0;
}