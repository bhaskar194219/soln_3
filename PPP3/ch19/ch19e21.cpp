/*
Define and test a Checked_iterator; that is, an iterator that “knows”
the size of its range and throws an exception if we try to access
outside that. Hint: §20.7.2.

*/


#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <list>

using std::string;
using std::vector;
using std::list;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

template<typename T>
class my_iterator {
private:
    //using pointer as iterator
    T* first = nullptr;
    T* last = nullptr;
    T* curr = nullptr;

    class out_of_range_err{};

public:
    using pointer = T*;
    my_iterator(T* f, T* l, T* c): first {f}, last{l}, curr{c} {}
    my_iterator() {}

    bool operator== (const my_iterator a) {
        return curr == a.curr; //Just compare current vector
    }

    bool operator!= (const my_iterator b) {
        return (!(*this == b));
    }

    T& operator* () {
        if (first == last) error("Empty vector");
        if (curr >= last || curr < first ) throw out_of_range_err{};

        return *curr;
    }

    my_iterator& operator++ () {
        if (curr == last) error("Bad input");
        ++curr;
        return *this;        
    }

    my_iterator& operator-- () {
        if (curr == first) error("Bad input");
        --curr;
        return *this;
    }

    my_iterator operator+= (int n) {
        if (n == 0) return *this;
        if (n > 0) {
            if (last - curr < n) error("Jumped too far");
        }
        else if (n < 0) {
            if (curr - first < (-n)) error("Jumped too early");
        }
        curr += n;
        return *this;
    }

    my_iterator operator-= (int n) {
        (*this) += (-n);
        return (*this);
    }

    my_iterator operator+ (int n) {
        my_iterator temp = *this; //Makes a copy
        temp += n;
        return temp;
    }

    my_iterator operator- (int n){
        my_iterator temp = *this;
        temp -= n;
        return temp;
    }


};

int main () {

    return 0;
}