/*
Implement a simple unique_ptr supporting only a constructor,
destructor, −>, *, and release(). Delete the assignment and copy
constructors

*/

#include <iostream>
#include <stdexcept>
#include <string>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}



template <typename T>
class unique_ptr {
private:
    T* pointer = nullptr;

public:

//------------------------------------------------------------------------------------------------------------------------------------------------
    unique_ptr(const unique_ptr& a) = delete; //FORBID copy constructor
    unique_ptr& operator= (const unique_ptr& a) = delete; //FORBID copy assignment
//-------------------------------------------------------------------------------------------------------------------------------------------

    explicit unique_ptr(T* a = nullptr): pointer{a} {} //explicit is to avoid immplicit conversions
    
    
    ~unique_ptr() { //Destructor
        delete pointer;
    }

    T& operator* () { //Since * is a prefix, it doesn't need any arguments, since it will be triggered only when unique_ptr then *, which is all we need
        return (*pointer);
    }

    /*
    operator->: if you return a raw pointer from it, the compiler automatically handles the member access (.b) for you.
    */
     T* const operator-> () const {
        return pointer; //-> just returns the raw pointer, and compiler deduces the rest
    }

    T* release() { //unique_ptr gives up its ownership
        T* p = pointer;
        pointer = nullptr;
        return p;
    }


    //constructor
    //destructor
    //->
    //*
    //release()

};

int main () {

    return 0;
}