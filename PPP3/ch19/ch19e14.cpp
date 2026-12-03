/*
Define a singly-linked list, Slist, in the style of std::list. Which
operations from list could you reasonably eliminate from Slist
because it doesn’t have back pointers?

*/

/*
    Need to modify erase
    Will have to remove -- operator from iterator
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

template<typename T>
concept Element = std::copyable<T> && std::destructible<T>;

template<Element T>
struct Link {
    Link* succ = nullptr; // successor (next) link
    T val = T {}; // the value

    Link(Link* s = nullptr, T v = T{}): succ{s }, val{v} {} //Constructor

};

template<Element T>
class Slist {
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
    Slist(Link<T>* f): first{f} {} //Contructor
    // ~Slist () {delete f; delete l;} //WRONG, just deleting first and last elements does not delete the whole list
    class iterator; // member type: iterator

    Slist() {
        // Allocate the dummy node, it does not have to be a real node, it can be a nullptr
        first = nullptr; // In an empty list, begin() == end()
    }
    
    ~Slist() { 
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
class Slist<T>::iterator {

public:

    //It was okay as is, but if we want to pass this to any std library function as a iterator, we need this 5 lines
    using iterator_category = std::forward_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;
    using pointer           = T*;
    using reference         = T&;

    Link<T>* curr; // current link

    iterator() = default;
    iterator(Link<T>* p) :curr{p} { }

    iterator& operator++() {curr = curr->succ; return *this; } // forward

    // Postfix (p++, p--) - C++ demands you also have postfix operators for it to be a valid iterator
    // The 'int' parameter is just a dummy value C++ uses to distinguish postfix from prefix
    iterator operator++(int) { iterator temp = *this; curr = curr->succ; return temp; } //ie for now we will use old value of *this, so we are returning temp, then *this is updated (curr = curr->succ)

    T& operator*() const { return curr->val; } // get value

    bool operator==(const iterator& b) const { return curr==b.curr; }
    bool operator!= (const iterator& b) const { return curr!=b.curr; }
};


template<Element T> // insert v into list after p
typename Slist<T>::iterator Slist<T>::insert(iterator p, const T& v) { //need "typename" here because the compiler doesn't know 'iterator' is a type yet
    Link<T>* current = p.curr; //get curr separately, then use it

    Link<T>* new_link = new Link<T> (current->succ, v);
    current->succ = new_link;

    return iterator(new_link);
}


template<Element T>
void Slist<T>::push_front(const T& v) { // insert v at front
    iterator old_start = begin();
    //be sure to change first
    Link<T>* current = old_start.curr;

    Link<T>* new_link = new Link<T> (current, v);

    first = new_link;
    }

template<Element T>
void Slist<T>::push_back(const T& v) { // insert v at end
    if (first == nullptr) {
        push_front(v); // Safely populate the empty list!
        return;
    }
    Link<T>* temp = get_tail();
    insert(iterator(temp), v);
}

template<Element T>
T& Slist<T>::front(){
    if (first == nullptr) error("Slist is empty"); // Good practice safety check
    return first->val;
}

template<Element T>
T& Slist<T>::back() {
    if (first == nullptr) error("Slist is empty"); // Good practice safety check
    
    return get_tail()->val;

}

//----------------------------------------------------------------------------------------------------------
template<Element T>
typename Slist<T>::iterator Slist<T>::erase(iterator p) {  // remove p from the list
    Link<T>* current = p.curr;
    
    // 1. Safety check
    if (current == nullptr) return p;

    // 2. Remember the next node
    Link<T>* temp = current->succ;

    // 3. Unlink the node
    if (current == first) {
        first = temp; 
    } else {
        Link<T>* prev = first;

        // Loop forward to find the node right behind 'current', just like we did in C
        for ( ; prev != nullptr && prev->succ != current; prev = prev->succ) {}

        // Wire the previous node around 'current'
        if (prev != nullptr) { //Always check for nullptr
            prev->succ = temp;
        }
    }
    
    // 4. Clean up memory and return
    delete current;
    return iterator(temp);
}

template<Element T>
void Slist<T>::pop_front() { // remove the first element
    if (first == nullptr) error("Empty list");
    erase(begin());
}

template<Element T>
void Slist<T>::pop_back() { // remove the last element
    if (first == nullptr) error("Empty list");
    Link<T>* temp = get_tail();
    erase(iterator(temp));
}

int main () {
    
    
    return 0;
}