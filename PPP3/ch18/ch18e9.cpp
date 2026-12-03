/*
Re-implement Vector::operator=() (§17.8.5) using an allocator
(§18.2) for memory management.

*/

#include <iostream>
#include <string>
#include <stdexcept>
#include <memory>
#include <initializer_list>


using std::initializer_list;
using std::string;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}


class Vector {

/*
    invariant:
    if 0<=n<sz, elem[n] is element n
    sz<=space;
    if sz<space there is space for (space-sz) doubles after elem[sz-1]
*/

private: 
    int sz; // the size
    double* elem; // pointer to the elements (or 0)
    int space; // number of elements plus number of free slots


public:
    Vector() : sz{0}, elem{nullptr}, space{0} { }

    explicit Vector(int s) :sz{s}, space{s}
    {   std::allocator<double> alloc;
        elem = alloc.allocate(sz);
        for (int i=0; i<sz; ++i)
            elem[i]=0; // elements are initialized
    }

    Vector(initializer_list<double> lst)
    : sz{static_cast<int>(lst.size())}, space{static_cast<int>(lst.size())} {
        std::allocator<double> alloc;
        elem = alloc.allocate(lst.size());
        std::copy(lst.begin(), lst.end(), elem);} // list initializer

    Vector& operator=(initializer_list<double> lst) {
        std::allocator<double> alloc;
        if (space >= lst.size()) {
            std::copy(lst.begin(), lst.end(), elem);
            std::destroy(elem + lst.size(), elem + space);
            sz = lst.size();
            return *this;
        }

        double* p = alloc.allocate(lst.size());
        std::copy(lst.begin(), lst.end(), p);
        alloc.deallocate(elem, space); //
        elem = p;
        sz = lst.size();
        space = sz;
        return *this;
    } // list assignment

    Vector(const Vector& v)  // copy constructor
    {
        std::allocator<double> alloc;
        elem = alloc.allocate(v.size());
        std::copy(v.begin(), v.end(), elem);
        sz = v.size();
        space = sz;
    }
    Vector& operator=(const Vector& v) // copy assignment
    {   
        if (this == &v) return *this;

        if (v.size() <= space) {
            std::copy(v.begin(), v.end(), elem);
            std::destroy(elem + v.sz, elem + sz);
            sz = v.size();
            return *this;
        }

        std::allocator<double> alloc;
        double* p = alloc.allocate(v.size());

        std::copy(v.begin(), v.end(), p);

        alloc.deallocate(elem, space); //
        elem = p;
        sz = v.size();
        space = sz;
        return *this;
    }

    ~Vector() { std::allocator<double> alloc; alloc.deallocate(elem, space); } // destructor

    double& operator[ ](int n) { return elem[n]; } // access: return referen

    const double& operator[](int n) const { return elem[n]; }

    int size() const { return sz; }
    int capacity() const { return space; }

    void resize(int newsize); // growth
    void push_back(double d);
    void reserve(int newalloc);

    double* begin() const { return elem; } // iteration support
    double* end() const { return elem+sz; }
};

int main () {

    return 0;
}