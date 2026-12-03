/*
Modify the program from the previous exercise so that once you
have entered the name-and-value pairs, you ask for names: In a
loop, when you enter a value, the program will output all the names
with that score or score not found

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

void scores_find (int n, std :: vector <std :: string> names, std :: vector <int> scores) {
int i;
bool found = false;
    std :: cout << "\nCorresponding name(s): \n";
    for (i = 0; i < names.size(); i++) {
        if (scores[i] == n) {
            found = true;
            std :: cout << names[i] << ' ';
        }

    }
    if (found) std::cout << '\n';
    if (!found) {
        std :: cout << "-----Error: Score not found-----\n";
    }
    return;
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

std :: cout << "\nEnter series of scores to get corresponding names\n"; //Ctrl + Z + Enter to end loop
int n;
for ( ;std :: cin >> n; ) {
scores_find(n, names, scores);

}


return 0;
}