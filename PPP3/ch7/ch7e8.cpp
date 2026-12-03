/*
Do the previous exercise but allow an arbitrary number of names.

*/


#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

int find_position(const std::string& a_name,const std::vector<std::string>& copy) {
    for(int i = 0; i < copy.size(); i++) {
        if (copy[i] == a_name) return i;
    }
    return -1; //name not found
}

int main () {
std::cout << "Enter names(single word), enter NoName to indicate end: \n";
std::vector<std::string> name;
std::vector<double> age;
int num_of_names;
for(num_of_names = 0; ; ) {
    bool repeated = false;
    bool invalid = false;
    std::string s;
    std::cin >> s;

    if(!std::cin) {
        std::cout << "Bad input\n";
        std::cin.clear(); // Clears the error flag
         std::cin.ignore(10000, '\n'); // Throws away the bad input up to the next newline
        continue;
    }

    for(char ch: s) {
    if (!isalpha(ch)) {
        std::cout << "Invalid name\n";
        invalid = true;
        break;
    }
    }
    if (invalid) continue;

    for(std::string &x: name) {
        if(x == s) {
            std::cout << "Repeated name\n";
            repeated = true;
            break;
        }
    }
    if (repeated == true) continue;
    if(s == "NoName") break;

    name.push_back(s);
    num_of_names++;
}


std::cout << "Now enter their respective ages: \n";

for (int i = 0; i < num_of_names; ) {
    double a;
    std::cin >> a;
    if(!std::cin) {
        std::cout << "Bad input\n";
        std::cin.clear(); // Clears the error flag
        std::cin.ignore(10000, '\n'); // Throws away the bad input up to the next newline
        continue;
    }

    if(a <= 0 || a > 110) {
        std::cout << "Invalid age\n";
        continue;
    }

    age.push_back(a);
    i++;

}
std::vector<std::string> copy = name;

std::cout << "\nOriginal pairs: \n";
for(int i = 0; i < num_of_names; i++) {
    std::cout << name[i] << ' ' << age[i] << '\n';
}

std::sort(name.begin(), name.end());

std::vector<double> age_sorted;

for (std::string z: name) {
    int j = find_position(z, copy);
    age_sorted.push_back(age[j]);
}

std::cout << "\nSorted pairs: \n";
for(int i = 0; i < num_of_names; i++) {
    std::cout << name[i] << ' ' << age_sorted[i] << '\n';
}

return 0;
}