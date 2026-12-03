/*
Define an Ovector that is like Pvector except that the [ ] and *
operators return a reference to the object pointed to by an element
rather than the pointer.

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <initializer_list>

using std::vector;
using std::string;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

template<typename T>
class Pvector {
private:
    vector<T*> v_ptrs;
    
public:
    //Will provide push_back, size(), and subscipting

    Pvector() {} //Default constructor
    
    Pvector(std::initializer_list<T*> lst) { //Constructor
        for (T* x: lst) {
            v_ptrs.push_back(x);
        }
    }

    void push_back (T* x) {
        v_ptrs.push_back(x);
    }

    size_t size () {
        return v_ptrs.size();
    }

    T& operator[] (int n) {
        return *(v_ptrs[n]);
    }

    //Need to define destructor, which will destroy each element it points to, and not just the pointers

    ~Pvector () {
    
        for (T* x: v_ptrs) {
            delete x;
        }

    }


};

int main () {

    return 0;
}