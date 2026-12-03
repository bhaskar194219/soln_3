/*
[1] Define template<typename T> struct S { T val; };.
[2] Add a constructor, so that you can initialize with a T.
[3] Define variables of types S<int>, S<char>, S<double>, S<string>, and
S<vector<int>>; initialize them with values of your choice.
[4] Read those values and print them.
[5] Make val private.
[6] Add a member function access() that returns a reference to val.
[7] Put the definition of access() outside the class.
[8] Do 4 again using access().
[9] Add a S<T>::operator=(const T&). Hint: Much simpler than §17.8.5. //This is for copy assignment, yes
[10] Provide const and non-const versions of access().
[11] Define a function template<typename T> read_val(T& v) that reads from cin into v.
[12] Use read_val() to read into each of the variables from exercise 3
except the S<vector<int>> variable.
[13] Bonus: Define input and output operators (>> and <<) for vector<T>s.
For both input and output use a { val, val, val } format. That will allow
read_val() to also handle the S<vector<int>> variable.
Remember to test after each step.

*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <initializer_list>
#include <algorithm>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

template <typename T>
struct S {
   // using value_type = T;
    S(): val{T{}} {};
    S (T init_val): val{init_val} {};
    T& access (); 
    const T& access () const {return val;}
    S<T>& operator= (const T&);
    

private:
    T val;
};


template <typename T>
std::istream& operator>> (std::istream& is, vector<T>& v) {
    
    char ch;
    char brace;
    T a;
    is >> brace;
    if (brace != '{') error("Expected {");

    for( ; is >> a; ){
        v.push_back(a);
        is >> ch;
        if (ch != ',' && ch != '}') {error("Bad input");}
        if (ch == '}') break;
    }
    
    return is;
}

template <typename T>
std::ostream& operator<< (std::ostream& os,const vector<T>& v) {
    os << "{ ";
    for (int i = 0; i < v.size(); i++) {
        os << v[i];
        if (i != v.size() - 1) os << ", ";
        else os << " ";
    }
    os << "} \n";
    //For both input and output use a { val, val, val } format.

    return os;
}



template <typename T>
S<T>& S<T>::operator= (const T& a) {
    val = a; //copy, shallow
    return *this; //pass self reference
}

template <typename T>
T& S<T>::access() {
    return val;
}

template <typename T>
std::istream& operator>> (std::istream& is, S<T>& a) {
    is >> a.access();
    return is;
}

template <typename T>
void read_val(T& v) {
    cin >> v.access();
}


template <typename T>
std::ostream& operator<< (std::ostream& os, const S<T>& a) {
    os << a.access();
    return os;
}


int main () {
    S<int> answer(21);
    S<char> letter('a');
    S<double> decimal(5.3);
    S<string> name("John");
    S<vector<int>> list_of_ints;
    
    cout << "Enter values for answer, letter, decimal, name: \n";
    read_val(answer); read_val(letter); read_val(decimal); read_val(name);

    cout << "Enter a list of ints: \n";
    cin >> list_of_ints;

    cout << "answer: " << answer << " letter: " << letter << " decimal: " << decimal << " name: " << name << '\n' << "List of ints: \n" 
         << list_of_ints;
    

    cout << '\n';
    
    S<char> o1;
    o1 = letter;
    cout << o1 << " Successfully copied\n";


    return 0;
}