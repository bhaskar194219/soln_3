/*
Design and implement a Name_pairs class holding (name,age) pairs
where name is a string and age is a double. Represent that as a
vector<string> (called name) and a vector<double> (called age)
member. Provide an input operation read_names() that reads a series
of names. Provide a read_ages() operation that prompts the user for
an age for each name. Provide a print() operation that prints out the
(name[i],age[i]) pairs (one per line) in the order determined by the
name vector. Provide a sort() operation that sorts the name vector in
alphabetical order and reorganizes the age vector to match.
Implement all “operations” as member functions. Test the class (of
course: test early and often).

*/

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>
#include <algorithm>

using std::string;
using std::vector;
using std::cout;
using std::cin;
using std::runtime_error;

inline void error (const string s) {
    throw runtime_error(s);
}

class Name_pairs {
public:
    //No need for default constructors, since we will read into them with read_names and read_ages
    void read_names(); //Reads a series of names
    void read_ages(); //Prompts users for age of each name
    void print() const; //Prints (name[i], age[i]) pairs (one per line). print() won't modify any objects
    void sort(); //Sorts the names in alphabetical order, and reorganizes the age vector to match
    bool is_empty() const; //Helper function, lets us know if vector is empty

private: 
    vector<string>name;
    vector<double>age;
    int find_position (const string& a_name, const vector<string>& copy);
    
};

void Name_pairs::read_names() {
    cout << "Enter a series of names(with NoName to indicate end): \n";
    for (;;) {
        bool repeated = false, invalid = false;
        string a_name;
        cin >> a_name;
        
        if (!cin) error("Bad input in name\n"); //Check if name was read successfully

        if (a_name == "NoName") break; //Break off when NoName is entered

        for(const char &ch: a_name) { //Check if the name contains any numbers (it shouldn't)
            if (!isalpha(ch)) {
                cout << "Invalid name\n";
                invalid = true;
                break;
            }
        }
        if (invalid) continue;
        
        for(const string &s: name) { //Check if name is repeated.
            if (a_name == s) {
                cout << "Repeated name\n";
                repeated = true;
                break;
            }
        }
        if (repeated) continue;

        name.push_back(a_name);
    }
    
    

    return;
}

bool Name_pairs::is_empty() const {
    return name.empty(); // or name.size() == 0
}

void Name_pairs::read_ages() {
    if (name.size() == 0) {
        cout << "Empty vector, cannot read ages into it\n";
        return;
    }

    cout << "\nEnter the respective ages for each name: \n";
    
    double an_age = 0;

    for(int i = 0; i < name.size(); ) {
        cin >> an_age;
        if (!cin) error("Bad input in age\n");
        if (an_age > 110 || an_age <= 0) {
            cout << "Age not in acceptable range\n";
            continue;
        }
        age.push_back(an_age);
        i++;
    }
}

void Name_pairs::print() const {
    if (name.size() == 0) {
        cout << "Empty vectors, nothing to print\n";
    }
    for (int i = 0; i < name.size(); i++) {
        cout << name.at(i) << ' ' << age.at(i) << '\n';
    }
    return;
}
int Name_pairs::find_position (const string& a_name, const vector<string>& copy) {
    for(int i = 0; i < copy.size(); i++) {
        if (copy[i] == a_name) return i;
    }
    return -1; //Name not found
}

void Name_pairs::sort()
 {
    vector<string>copy = name;
    vector<double>age_copy = age;
    std::sort(name.begin(), name.end());

    int k = 0;
    for(string& z: name) {
        age[k++] = age_copy[find_position(z, copy)];
    }

}

int main ()
try {
Name_pairs pairs; //declaring variable

pairs.read_names();

if (pairs.is_empty()) {
    cout << "Empty Vectors\n";
    return 1;   
    }

else {

    pairs.read_ages();

    cout << "\nOriginal Pairs: \n";    
    pairs.print();

    cout << '\n' << "Sorted Pairs: \n";

    pairs.sort();
    pairs.print();

    return 0;
}
}
catch (runtime_error &e) {
    std::cerr << "Error: " << e.what();
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}