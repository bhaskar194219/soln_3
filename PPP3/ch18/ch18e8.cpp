/*
Implement an allocator (§18.2) using the most basic standardlibrary
allocation functions malloc() and free(). Get Vector as
defined by the end of §18.3 to work for a few simple test cases.

*/




#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <concepts>
#include <cstddef>
#include <limits>
#include <memory>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

//-----------------------------------------------------------------------------------------------------------------------------------------
//                                          Defining the concepts Element, & Allocator (Can ignore)
template<typename A>
concept Allocator = requires(A a, std::size_t n, typename A::value_type* p) {
    typename A::value_type;                                     // Must define a value_type
    
    { a.allocate(n) } -> std::same_as<typename A::value_type*>; // allocate() must return a pointer
    { a.deallocate(p, n) } -> std::same_as<void>;               // deallocate() must return void
};


template<typename T>
concept Element = std::copyable<T> && std::destructible<T>;

//--------------------------------------------------------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------------------------------------------
//                                                  Partly Defining allocator class and its functions
//                                          Note: use std::allocator from #include <memory>, and not what i wrote here
template<typename T>
class allocator {
public:
    using value_type = T;
    T* allocate(int n); // allocate space for n objects of type T
    void deallocate(T* p, int n); // deallocate n objects of type T starting a

};

template <typename T>
T* allocator<T>::allocate(int n) {
    T* a = static_cast<T*> (malloc(sizeof(*a)*n));
    return a;
}

template<typename T>
void allocator<T>::deallocate(T* p, int n) {
    free(p); //it remember's how big the block it allocated was
}
//-----------------------------------------------------------------------------------------------------------------------------------------------


struct out_of_range { /* ... */ }; // class used to report range access errors


template<Element T, Allocator A = allocator<T>> //By default A will be of type allocator
class Vector {
    int sz; // the size
    T* elem; // a pointer to the elements
    int space; // size + free space

public:

    explicit Vector(int s);
    T& at(int n); // checked access
    const T& at(int n) const; // checked access
    T& operator[](int n); // unchecked access
    const T& operator[](int n) const; // unchecked access
    void resize(int newsize, T val = T()); // growth
    void push_back(const T& val);
    void reserve(int newalloc);

    ~Vector() {
    A alloc;
    std::destroy(elem, elem + sz); // Destroy the objects
    alloc.deallocate(elem, space); // Free the raw memory
}

// ...
};

template<Element T, Allocator A>
void Vector<T,A>::reserve(int newalloc)
{   A alloc;
    if (newalloc<=space) // never decrease allocation
        return;
    T* p = alloc.allocate(newalloc); // allocate new space
    std::uninitialized_move(elem,&elem[sz],p); // move elements into uninitialize
    std::destroy(elem,elem + sz); // destroy old elements
    alloc.deallocate(elem,space); // deallocate old space
    elem = p;
    space = newalloc;
}

template<Element T, Allocator A>
void Vector<T,A>::push_back(const T& val)
{
    reserve((space==0) ? 8:2*space); // get more space
    std::construct_at(&elem[sz],val); // add val at end
    ++sz; // increase the size
}


template<Element T, Allocator A>
void Vector<T,A>::resize(int newsize, T val)
{
    reserve(newsize);
    if (sz<newsize)
    std::uninitialized_fill(&elem[sz],&elem[newsize],val); // initialize adde
    if (newsize<sz)
    std::destroy(&elem[newsize],&elem[sz]); // destroy surplu
    sz = newsize;

}

template<Element T, Allocator A>
T& Vector<T,A>::at(int n)
{
    if (n<0 || sz<=n)
    throw out_of_range();
    return elem[n];
}


template<Element T, Allocator A>
const T& Vector<T,A>::at(int n) const
{
    if (n<0 || sz<=n)
    throw out_of_range();
    return elem[n];
}


template<Element T, Allocator A>
T& Vector<T,A>::operator[](int n) // as before
{
    return elem[n];
}

template<Element T, Allocator A>
const T& Vector<T,A>::operator[](int n) const // as before
{
    return elem[n];
}


void print_some(Vector<int>& v)
{
    int i = -1;
    while(cin>>i && i!=-1)
    try {
        cout << "v[" << i << "]==" << v.at(i) << "\n";
    }

    catch(out_of_range) {
        cout << "bad index: " << i << "\n";
    }
}

int reasonable_size = std::numeric_limits<int>::max(); // largest int (possibly ~2 billion)

template<Element T, Allocator A>
Vector<T, A>::Vector(int s): sz{s}, space{s}
{
    if (s < 0 || s > reasonable_size)
    throw std::length_error{"size too large for Vector"};
    A alloc;
    elem = alloc.allocate(s);
    for (int i = 0; i < sz; i++)
    std::construct_at(&elem[i], T{});
}

int main () {

    return 0;
}