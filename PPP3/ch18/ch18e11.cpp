/*
Design and implement a Counted_ptr<T> that is a type that:
1. holds a pointer to an object of type T and 
2. a pointer to a “use count” (an int) shared by all counted pointers to the SAME object of type T.
3. The use count should hold the number of counted pointers pointing to a given T. 
4. Let the Counted_ptr’s constructor allocate a T object and a use count on the free store. 
5. Let Counted_ptr’s constructor take an argument to be used as the initial value of the
   T elements. 
6. When the last Counted_ptr for a T is destroyed, Counted_ptr’s destructor should delete the T. 
7. Give the Counted_ptr operations that allow us to use it as a pointer. 

This is an example of a “smart pointer” used to ensure that an object doesn’t get
destroyed until after its last user has stopped using it.

Write a set of test cases for Counted_ptr using it as an argument in calls,
container elements, etc.

*/

#include <iostream>
#include <vector>

using std::vector;


template <typename T>
class Counted_ptr {
private:
    T* pointer = nullptr; //it will not take raw pointers, it will point to memory allocated from the free store
    int* use_count_ptr = nullptr; //how many number of counted pointers there are to SAME object type T
   
public:
    explicit Counted_ptr(T val): pointer{new T{val}} { //it creates a pointer to the free store allocated memory holding the value
        use_count_ptr = new int{1}; //Because when you allocate it, only current pointer is pointing to it, so 1
    }
    
    int get_use_count () {return *use_count_ptr;}

    Counted_ptr(const Counted_ptr& c) {
        pointer = c.pointer; //make both point to same object
        use_count_ptr = c.use_count_ptr;
        (*use_count_ptr)++;
    }

    Counted_ptr& operator= (const Counted_ptr& c) {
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

    vector<double> v;
    v.push_back(*answer);
    std::cout << v[0] << '\n';

    Counted_ptr<double> ans = answer;
    std::cout << "Use count: " << ans.get_use_count() << '\n';


    return 0;
}

