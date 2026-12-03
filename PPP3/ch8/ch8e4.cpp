/*
Do the previous exercise again but implement Name_pairs using a
Name_pair class 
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

    //We will nest a class Name_pair inside Name_pairs, and makes its own 1 vector
public:

    class Name_pair {
    public:
        string name;
        double age;
        bool operator==(const Name_pair& other) const { //This operator helps us compare variables of type Name_pair for sorting
            return (name == other.name) && (age == other.age);
        }
    };

    //No need for default constructors, since we will read into them with read_names and read_ages

    void read_names(); //Reads a series of names
    void read_ages(); //Prompts users for age of each name
    //void print() const; //Prints (name[i], age[i]) pairs (one per line). print() won't modify any objects
    void sort(); //Sorts the names in alphabetical order, and reorganizes the age vector to match
    bool is_empty() const; //Helper function, lets us know if vector is empty

    const vector<Name_pair>& find_data () const {
        return data;
    }


private: 

    vector<Name_pair> data; //This will be our primary vector now, we need to pushback a type namepair, canr just push back a name
   
    int find_position (const string& a_name, const vector<Name_pairs::Name_pair>& copy);
    
};



std::ostream& operator<< (std::ostream& os, const Name_pairs& d) {  //DONT forget & after ostream
    
    if (d.is_empty()) { //We basically wrote print() here, just replaced std::cout with os, and to check if its empty, we did is_empty
        os << "Empty vectors, nothing to print\n";
    }
    for (int i = 0; i < d.find_data().size(); i++) { //since this is outside of class, we cannot directly refer to name, so we will 
        //access d, call find_names through it which returns name.
        os << d.find_data()[i].name << ' ' << d.find_data()[i].age << '\n';
    }
        
    return os; //We MUST return os
}

bool operator== (const Name_pairs& d1, const Name_pairs& d2) { //this one deals with == function, and doesnt need any output stream in argument or return
    return (  (d1.find_data() == d2.find_data() ) ); //we can directly compare vectors of NORMAL types, and NOT of custom types, this == operator is defined by us
    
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
        
        for(int j = 0; j < data.size(); j++) { //Check if name is repeated.
            string s = data[j].name;
            if (a_name == s) {
                cout << "Repeated name\n";
                repeated = true;
                break;
            }
        }
        if (repeated) continue;

        data.push_back({ .name = a_name, .age = 0}); //or just ({a_name, 0})
        
    }
    
    

    return;
}

bool Name_pairs::is_empty() const {
    return data.empty(); // or data.size() == 0
}

void Name_pairs::read_ages() {
    if (data.size() == 0) {
        cout << "Empty vector, cannot read ages into it\n";
        return;
    }

    cout << "\nEnter the respective ages for each name: \n";
    
    double an_age = 0;

    for(int i = 0; i < data.size(); ) {
        cin >> an_age;
        if (!cin) error("Bad input in age\n");
        if (an_age > 110 || an_age <= 0) {
            cout << "Age not in acceptable range\n";
            continue;
        }
        data[i++].age = an_age;
        
        
    }
}

/*
void Name_pairs::print() const {
    if (data.size() == 0) {
        cout << "Empty vectors, nothing to print\n";
    }
    for (int i = 0; i < data.size(); i++) {
        cout << data[i].name << ' ' <<  data[i].age << '\n';
    }
    return;
}
*/

int Name_pairs::find_position (const string& a_name, const vector<Name_pairs::Name_pair>& copy) { //since Name_pair is class defined inside class Name_pairs
    for(int i = 0; i < copy.size(); i++) {
        if (copy[i].name == a_name) return i;
    }
    return -1; //Name not found
}

bool sort_by_name (const Name_pairs::Name_pair& a,const Name_pairs::Name_pair& b) {
    return a.name < b.name;
}

void Name_pairs::sort()
 {  //We will pass sorting function separately
    vector<Name_pairs::Name_pair>copy = data;
    
    std::sort(data.begin(), data.end(), sort_by_name);

    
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