/*
Sometimes, it is desirable that an empty vector be as small as
possible. For example, someone might use
vector<vector<vector<int>>> a lot but have most element vectors
empty. Define a Vector so that sizeof(Vector<int>)==sizeof(int*), that
is, so that the Vector itself consists only of a pointer to a
representation consisting of the elements, the number of
elements, and the space pointer.

*/

#include <iostream>
#include <initializer_list>

using std::initializer_list;

template<typename T> 
struct details {
    int sz = 0;
    T* elem = nullptr;
    int space = 0;
    details(int s): elem{new T[s]}, space{s}, sz{s} {}
    ~details() {delete[] elem;}
};

template<typename T> // for all types T (just like in math)
class Vector {
    details<T>* vec_details; //DON'T FORGET <T>

public:
    Vector() : vec_details{nullptr} { }

    explicit Vector(int s) : vec_details{new details<T>{s}}
    {
        for (int i=0; i < vec_details->sz; ++i)
           vec_details->elem[i] = 0; // elements are initialized
    }

    Vector(initializer_list<T>); // list constructor
    Vector& operator=(initializer_list<T>); // list assignment

    Vector(const Vector&); // copy constructor
    Vector& operator=(const Vector&); // copy assignment

    Vector(Vector&&); // move constructor
    Vector& operator=(Vector&&); // move assignment
    
    ~Vector() { delete vec_details; } // destructor

    T& operator[](int n) { return vec_details->elem[n]; } // access: return reference
    const T& operator[](int n) const {return vec_details->elem[n]; }

    int size() const {if (vec_details == nullptr) return 0;  return vec_details->sz; } // the current size
    int capacity() const {if (vec_details == nullptr) return 0; return vec_details->space; } // the current capacity

    void resize(int newsize); // growth
    void push_back(const T& d);
    void reserve(int newalloc);

    T* begin() const { if (vec_details == nullptr) return nullptr; return vec_details->elem; } // iteration support
    T* end() const { if (vec_details == nullptr) return nullptr; return vec_details->elem+ vec_details->sz; }
};

template<typename T>
bool operator==(const Vector<T>&, const Vector<T>&);

template<typename T>
bool operator!=(const Vector<T>&, const Vector<T>&);