/*
Modify the program from the previous exercise so that once you
have entered the name-and-value pairs, you ask for values: In a
loop, when you enter a name, the program will output the
corresponding score or name not found.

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

int search_value (std :: string name, std :: vector <std :: string> names) {
int i;
    for (i = 0; i < names.size(); i++) {
        if (name == names[i]) return i;

    }
    return -1;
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

}

std :: cout << "\nEnter series of names to get corresponding values\n"; //Ctrl + Z + Enter to end loop
std :: string input;
for ( ;std :: cin >> input; ) {
int position = search_value(input, names);
if (position == -1) {
    std :: cout << "Name not found\n";}
else {
    std :: cout << "Corresponding value: " << scores[position] << "\n\n"; 
}

}


return 0;
}