/*
We don’t really need a “real” one-past-the-end Link for a list. Modify
your solution to the previous exercise to use nullptr to represent a
pointer to the (nonexistent) one-past-the-end Link (list<Elem>::end());
that way, the size of an empty list can be equal to the size of a
single pointer.

*/


#include <iostream>
#include <concepts>
#include <iterator>
#include <string>
#include <vector>
#include <stdexcept>
#include <list>
#include <algorithm>

using std::vector;
using std::string;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

template<std::input_iterator Iter>
Iter high(Iter first, Iter last)
// return an iterator to the element in [first,last) that has the highest value
{
    Iter high = first;
    for (Iter p = first; p!=last; ++p)
        if (*high<*p)
            high = p;
    return high;
}

template<typename T>
concept Element = std::copyable<T> && std::destructible<T>;

template<Element T>
struct Link {
    Link* prev = nullptr; // previous link
    Link* succ = nullptr; // successor (next) link
    T val = T {}; // the value

    Link(Link* p = nullptr, Link* s = nullptr, T v = T{}): prev{p}, succ{s }, val{v} {} //Constructor

};

template<Element T>
class List {
    Link<T>* first = nullptr;
    // ... representation and implementation details ...
    Link<T>* get_tail () {
        if (first == nullptr) return nullptr;
        Link<T>* tail = first;
        for ( ; tail->succ != nullptr; tail = tail->succ) {}
        return tail;
    }
public:
    // ... constructors, destructor, etc. ...
    List(Link<T>* f): first{f} {} //Contructor
    // ~List () {delete f; delete l;} //WRONG, just deleting first and last elements does not delete the whole list
    class iterator; // member type: iterator

    List() {
        // Allocate the dummy node
         //Don't need an actual node, it can be a nullptr 
        first = nullptr; // In an empty list, begin() == end()
    }
    
    ~List() { 
        //A loop to transverse through each element and delete them
        Link<T>* q = first;
        for ( ; q != nullptr; ) {
            auto temp = q;
            q = q->succ;
            delete temp;
        }
        //No need to delete q since it now at nullptr
    }

    iterator begin() {return iterator(first);} // iterator to first element
    iterator end() {return iterator(nullptr);} // iterator to one beyond last element

    iterator insert(iterator p, const T& v); // insert v into list after p
    iterator erase(iterator p); // remove p from the list

    void push_back(const T& v); // insert v at end
    void push_front(const T& v); // insert v at front

    void pop_front(); // remove the first element
    void pop_back(); // remove the last element

    /*
        begin() returns ITERATOR to 1st element
        end() returns iterator to one AFTER the last element

        front() returns REFERENCE, ie actual value of 1st element
        back() returns ACTUAL value (reference) of LAST element
    
    */

    T& front(); // the first element
    T& back(); // the last element
};


template<Element T>
class List<T>::iterator {

public:

    //It was okay as is, but if we want to pass this to any std library function as a iterator, we need this 5 liines
    using iterator_category = std::forward_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;
    using pointer           = T*;
    using reference         = T&;

    Link<T>* curr; // current link

    iterator() = default;
    iterator(Link<T>* p) :curr{p} { }

    iterator& operator++() {curr = curr->succ; return *this; } // forward
    iterator& operator--() { curr = curr->prev; return *this; } // backward

    // Postfix (p++, p--) - C++ demands you also have postfix operators for it to be a valid iterator
    // The 'int' parameter is just a dummy value C++ uses to distinguish postfix from prefix
    iterator operator++(int) { iterator temp = *this; curr = curr->succ; return temp; } //ie for now we will use old value of *this, so we are returning temp, then *this is updated (curr = curr->succ)
    iterator operator--(int) { iterator temp = *this; curr = curr->prev; return temp; }

    T& operator*() const { return curr->val; } // get value

    bool operator==(const iterator& b) const { return curr==b.curr; }
    bool operator!= (const iterator& b) const { return curr!=b.curr; }
};


template<Element T> // insert v into list after p
typename List<T>::iterator List<T>::insert(iterator p, const T& v) { //need "typename" here because the compiler doesn't know 'iterator' is a type yet
    Link<T>* current = p.curr; //get curr separately, then use it
    Link<T>* new_link = new Link<T> (current, current->succ, v);
    if (current->succ) current->succ->prev = new_link;
    current->succ = new_link;
    return iterator(new_link);
}


template<Element T>
void List<T>::push_front(const T& v) { // insert v at front
    iterator old_start = begin();
    //be sure to change first
    Link<T>* current = old_start.curr;

    Link<T>* new_link = new Link<T> (nullptr, current, v);

    if (current) current->prev = new_link;
    first = new_link;
    }

template<Element T>
void List<T>::push_back(const T& v) { // insert v at end
    if (first == nullptr) {
        push_front(v); // Safely populate the empty list!
        return;
    }
    Link<T>* temp = get_tail();
    insert(iterator(temp), v);
}

template<Element T>
T& List<T>::front(){
    if (first == nullptr) error("List is empty"); // Good practice safety check
    return first->val;
}

template<Element T>
T& List<T>::back() {
    if (first == nullptr) error("List is empty"); // Good practice safety check
    
    return get_tail()->val;

}

template<Element T>
typename List<T>::iterator List<T>::erase(iterator p) {  // remove p from the list
    Link<T>* current = p.curr;
    if (current == first) first = first->succ;
    if (current == nullptr) return p;
    if (current->prev) current->prev->succ = current->succ;
    if (current->succ) current->succ->prev = current->prev;
    current->prev = nullptr;
    Link<T>* temp = current->succ;
    current->succ = nullptr;
    delete current;
    return iterator(temp);
    
}

template<Element T>
void List<T>::pop_front() { // remove the first element
    if (first == nullptr) error("Empty list");
    erase(begin());
}

template<Element T>
void List<T>::pop_back() { // remove the last element
    if (first == nullptr) error("Empty list");
    Link<T>* temp = get_tail();
    erase(iterator(temp));
}

void f()
{
    List<int> lst;
    for (int x; cin >> x; )
    lst.push_front(x);
    List<int>::iterator p = high(lst.begin(), lst.end());
    cout << "the highest value was " << *p << '\n';
}

int main () {
    f();
    
    return 0;
}