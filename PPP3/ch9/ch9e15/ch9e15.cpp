/*
Write a program to read a file of whitespace-separated numbers and
output them in order (lowest value first), one value per line. Write a
value only once, and if it occurs more than once write the count of
its occurrences on its line. For example, 75573 117 5 should give
3
5 3
7 2
117

*/


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>
#include <iomanip>
#include <algorithm>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

struct num_freq {
    double num;
    int occurence = 0;
};

vector<num_freq> split (std::istream& ifs) {

    vector<num_freq> numbers;
    

    for (double num; ifs >> num;  ) {
        bool repeated = false;
        
        for (num_freq& a: numbers) {
            if (a.num == num) {
                repeated = true;
                //ie now we know the number is repeated
                a.occurence++;
            } 
        }

        if (!repeated) numbers.push_back({num, 1});
    }

    return numbers;

}

bool num_freq_compare (const num_freq& a, const num_freq& b) { //always use BOOL for comparing with sort, and NOT INT
    return a.num < b.num; 
}

std::ostream& operator<< (std::ostream& os, const num_freq& a) {
    os << a.num;
    if (a.occurence > 1) os << '\t' << a.occurence;
    return os;
}


int main () {
    cout << "Enter name of input file: \n";

    string iname;
    cin >> iname;
    if (!cin) error("Bad input\n");

    std::ifstream ifs {iname};
    if (!ifs) error("Can't open input file\n");

    vector<num_freq> numbers = split(ifs);
    std::sort(numbers.begin(), numbers.end(), num_freq_compare); //give sort a function to help compare user defined type
    
    //Need to check occurence also

    for (int i = 0; i < numbers.size(); i++) {
        cout << numbers[i] << '\n';
    }

    return 0;

}