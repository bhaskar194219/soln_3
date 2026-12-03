/*
Define a class Name_value that holds a string and a value. Rework
exercise 20 in Chapter 3 to use a vector<Name_value> instead of two
vectors.

*/

/*
(ch3 ex 20 qn for reference)
Modify the program from the previous exercise so that once you
have entered the name-and-value pairs, you ask for names: In a
loop, when you enter a value, the program will output all the names
with that score or score not found


*/


#include <iostream>
#include <string>
#include <vector>

class Name_value {
    public: //this line is important, because all lines are private by default
    std::string a_name;
    int a_score;
    Name_value (): a_name{""}, a_score{0} {}; //default constructor, initializees it to "" and 0.
    Name_value(std::string &a_name2, int numbr): a_name{a_name2}, a_score{numbr} {}; //if we give a name, and score as input, it will store that

};


bool seen (std :: string name, std :: vector <Name_value> &name_values) {
for (int i = 0; i < name_values.size(); i++) {
    if (name_values[i].a_name == name) return true;
}
return false;
}

void scores_find (int n, std :: vector <Name_value> &name_values) {
int i;
bool found = false;
    std :: cout << "\nCorresponding name(s): \n";
    for (i = 0; i < name_values.size(); i++) {
        if (name_values[i].a_score == n) {
            found = true;
            std :: cout << name_values[i].a_name << ' ';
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

std::vector<Name_value> name_values;


std :: cout << "\nEnter series of names (1 word) and values: \n";
for ( ;; ) {

std :: cin >> name >> score; //not considering score as age so I will assume they can be negative as well.

if (seen(name, name_values)) {
    std :: cout << "Error: same name entered twice, ending loop..\n"; break;
}

if (name ==  "NoName" && score == 0) break;

Name_value t(name, score);
name_values.push_back(t);


}

std :: cout << "\nEnter series of scores to get corresponding names\n"; //Ctrl + Z + Enter to end loop
int n;
for ( ;std :: cin >> n; ) {
scores_find(n, name_values);

}


return 0;
}