/*
Define an Ownership_vector that holds pointers to objects like Pvector
but provides a mechanism for the user to decide which objects are
owned by the vector (i.e., which objects are deleted by the
destructor). Hint: This exercise is simple if you were awake for
Chapter 11.

*/

/*
    Parallel Vectors: Keep two vectors inside your class. vector<T*> v_ptrs; and vector<bool> v_owned;. If v_owned[i] is true, 
    you delete v_ptrs[i] in the destructor.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

template<typename T>
class Ownership_vector {
private:
    vector<T*> v_ptrs;
    vector<bool> v_owned;

public:
    Ownership_vector() {} //Default constructor
    Ownership_vector(vector<T*> vp, vector<bool> vo): v_ptrs{vp}, v_owned{vo} {
        if (v_ptrs.size() != v_owned.size()) error("Invalid input, both vectors must be the same size");
    } //Constructor

    
    void push_back (T* x, bool is_owned) {
        v_ptrs.push_back(x);
        v_owned.push_back(is_owned);
    }

    size_t size () {
        return v_ptrs.size();
    }

    T& operator[] (int n) {
        return *(v_ptrs[n]);
    }

    ~Ownership_vector() { //Destructor
        for (int i = 0; i < v_ptrs.size(); i++) {
            if (v_owned[i]) delete v_ptrs[i];
        }
    }

};

int main () {

    return 0;
}