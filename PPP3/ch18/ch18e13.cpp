/*
Write a Tracer class where its constructor prints a string and its
destructor prints a string. Give the strings as constructor
arguments. Use it to see where RAII management objects will do
their job (i.e., experiment with Tracers as local objects, member
objects, global objects, objects allocated by new, etc.). Then add a
copy constructor and a copy assignment so that you can use Tracer
objects to see when copying is done.

*/

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>

using std::vector;
using std::string;
using std::cout;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

class Tracer {
private:
    string start_msg;
    string end_msg;
    string copy_const_msg;
    string cpy_asgn_msg;

public:
    Tracer(const string& sm, const string& em, const string& ccm, const string& cam): start_msg{sm}, end_msg{em}, copy_const_msg{ccm}, 
    cpy_asgn_msg{cam} {
        cout << start_msg << '\n';

    }

    Tracer(const Tracer& t) {
        copy_const_msg = t.copy_const_msg;
        cpy_asgn_msg = t.cpy_asgn_msg;
        start_msg = t.start_msg;
        end_msg = t.end_msg;
        cout << copy_const_msg << '\n';
    }

    Tracer& operator= (const Tracer& t) {
        if (this == &t) return *this;
        copy_const_msg = t.copy_const_msg;
        cpy_asgn_msg = t.cpy_asgn_msg;
        start_msg = t.start_msg;
        end_msg = t.end_msg;
        cout << cpy_asgn_msg << '\n';
        return *this;
    }

    ~Tracer() {
        cout << end_msg << '\n';
        start_msg = "";
        end_msg = "";
        copy_const_msg = "";
        cpy_asgn_msg = "";
    }

    
};


template <typename T>
class Counted_ptr {
private:
    T* pointer = nullptr; //it will not take raw pointers, it will point to memory allocated from the free store
    int* use_count_ptr = nullptr; //how many number of counted pointers there are to SAME object type T
    Tracer a {"constructing...", "deleting...", "Copy Construction", "Copy assignment"};

   
public:
    
    explicit Counted_ptr(T val): pointer{new T{val}} { //it creates a pointer to the free store allocated memory holding the value
        use_count_ptr = new int{1}; //Because when you allocate it, only current pointer is pointing to it, so 1
    }
    
    int get_use_count () {return *use_count_ptr;}

    Counted_ptr(const Counted_ptr& c): a{c.a} {

        pointer = c.pointer; //make both point to same object
        use_count_ptr = c.use_count_ptr;
        (*use_count_ptr)++;
    }

    Counted_ptr& operator= (const Counted_ptr& c) {
        a = c.a;
        if (this == &c) return *this;
        (*use_count_ptr)--; //since now it points to something else, use count is reduced
        if (*use_count_ptr == 0) {
            delete pointer;
            delete use_count_ptr;
        }
        pointer = c.pointer;
        use_count_ptr = c.use_count_ptr;
        (*use_count_ptr)++; //c's use count increased
        return *this;
    }   

    T& operator* () { 
        return (*pointer);
    }

    T* const operator-> () const {
        return pointer; //-> just returns the raw pointer, and compiler deduces the rest
    }

    ~Counted_ptr() {
        (*use_count_ptr)--;
        if (*use_count_ptr == 0) {
            delete pointer;
            delete use_count_ptr;
        }
    }
};

int main () {
    Counted_ptr<double> answer (42.0);
    std::cout << *answer << '\n';


    Counted_ptr<double> ans = answer;
    std::cout << "Use count: " << ans.get_use_count() << '\n';


    return 0;
}

