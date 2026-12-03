/*
Define a range-checked iterator for list (a bidirectional iterator).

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
class rc_iter {
private:
    using std_iter = typename list<T>::iterator;
    std_iter first;
    std_iter curr;
    std_iter last;
 
    class out_of_range_err {}; //Empty class to be treated like throwing exceptions

public:
    //5 essential lines, required for this iterator to be able to be passed to std library functions
    using pointer = T*;
    using reference = T&;
    using difference_type = std::ptrdiff_t;
    using value_type = T;
    using iterator_category = std::bidirectional_iterator_tag;

    rc_iter(std_iter f, std_iter l, std_iter c): first{f}, last{l}, curr{c} {}

    bool operator== (const rc_iter a) {
        return curr == a.curr; //Just compare current vector
    }

    bool operator!= (const rc_iter b) {
        return (!(*this == b));
    }

    T& operator* () {
        if (first == last) error("Empty vector");
        if (curr == last ) throw out_of_range_err{}; //Since our ++ and -- are range checked, only out of range error can occur at "last"

        return *curr;
    }

    rc_iter& operator++ () {
        if (curr == last) error("Bad input");
        ++curr;
        return *this;        
    }

    rc_iter& operator-- () {
        if (curr == first) error("Bad input");
        --curr;
        return *this;
    }



};

int main () {

    return 0;
}