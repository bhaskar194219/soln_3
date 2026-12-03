/*
Replace Name_pair::print() with a (global) operator << and define ==
and != for Name_pairs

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

    const vector<string>& find_names () const{ //that const on end is important
        return name;
    }
    const vector<double>& find_ages () const{
        return age;
    }

private: 
    vector<string>name;
    vector<double>age;
    int find_position (const string& a_name, const vector<string>& copy);
    
};

/*
void Name_pairs::print() const {
    if (name.size() == 0) {
        cout << "Empty vectors, nothing to print\n";
    }
    for (int i = 0; i < name.size(); i++) {
        cout << name.at(i) << ' ' << age.at(i) << '\n';
    }
    return;
}
*/

std::ostream& operator<< (std::ostream& os, const Name_pairs& d) {  //DONT forget & after ostream
    //we are defining a fn, with output type ostream, name operator<<, ie it deals 
    //with << operator, and it takes ostream as input, and returns ostream, it also takes Name_pairs class as input
    //It needed ostream as input, which will be given by cout<<

    if (d.is_empty()) { //We basically wrote print() here, just replaced std::cout with os, and to check if its empty, we did is_empty
        os << "Empty vectors, nothing to print\n";
    }
    for (int i = 0; i < d.find_names().size(); i++) { //since this is outside of class, we cannot directly refer to name, so we will 
        //access d, call find_names through it which returns name.
        os << d.find_names().at(i) << ' ' << d.find_ages().at(i) << '\n';
    }
        
    return os; //We MUST return os
}

bool operator== (const Name_pairs& d1, const Name_pairs& d2) { //this one deals with == function, and doesnt need any output stream in argument or return
    return (  (d1.find_names() == d2.find_names()) 
    && (d1.find_ages() == d2.find_ages()) //we can directly compare vectors
    );
}

bool operator!= (const Name_pairs& d1, const Name_pairs& d2) {
    return ( !(d1 == d2));
}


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

    cout << "\nOriginal Pairs: \n" << pairs;    
   
    pairs.sort();
    cout << '\n' << "Sorted Pairs: \n" << pairs;     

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