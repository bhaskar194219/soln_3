/*
Write a program where you first enter a set of name-and-value pairs,
such as Joe 17 and Barbara 22. For each pair, add the name to a vector
called names and the number to a vector called scores (in
corresponding positions, so that if names[7]=="Joe" then
scores[7]==17). Terminate input with NoName 0. Check that each
name is unique and terminate with an error message if a name is
entered twice. Write out all the (name,score) pairs, one per line.

*/
#include <iostream>
#include <string>
#include <vector>

bool seen (std :: string name, std :: vector <std :: string> &names) {
for (std::string x : names) {
    if (x == name) return true;
}
return false;
}

int main () {
std :: string name;
int score;
std :: vector <std :: string> names;
std :: vector <int> scores;

std :: cout << "\nEnter series of names (1 word) and values: \n";
for ( ;; ) {

std :: cin >> name >> score; //not considering score as age so I will assume they can be negative as well.

if (seen(name, names)) {
    std :: cout << "Error: same name entered twice, ending loop..\n"; break;
}

if (name ==  "NoName" && score == 0) break;

names.push_back(name);
scores.push_back(score);
std :: cout << '\n';
}

for (int i = 0; i < names.size(); i++) {
    std :: cout << names[i] << ' ' << scores[i] << '\n';
}

return 0;
}