/*
1. Write a class Ptr that has as a double* private member called p. 
2. Give Ptr the essential operations as described in §17.5. 
3. A constructor should take a double argument, allocate a double on the free store, assign the pointer to
   it to p, and copy the argument into *p. 
4. Give Ptr an operator * that allows you to read and write *p. 
5. Test Ptr.

*/

/*
Essential operations-:
Constructors from one or more arguments
Default constructor
Copy constructor (copy object of same type;)
Copy assignment (copy object of same type;)
Move constructor (move object of same type;)
Move assignment (move object of same type;)
Destructor
*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using std::cout;
using std::cin;
using std::vector;
using std::string;

class Ptr {
private:
    double* p; //equivalent to elem in our Vector

public:
    double* get_p () {return p;}    

    Ptr(double* a): p{a} {}; //Constructor from 1 argument
    Ptr(): p{nullptr} {}; //Default constructor

    Ptr(const Ptr& v); //Copy constructor
    Ptr& operator= (const Ptr& v); //Copy Assignment. Will return self reference, ie return *this;

    Ptr(Ptr&& v); //Move constructor
    Ptr& operator= (Ptr&& v); //Move assignment

    ~Ptr() {delete p;} //Destructor

    Ptr(double a); //Constructor from 1 argument
    
    double& operator* () {return *p;} //Allows to return reference to *p, so we can read and write it

};

Ptr::Ptr(double a): p{new double} { 
    *p = a;
}

Ptr::Ptr(const Ptr& v): p{new double} { //Would have allocated new double[v.size()] etc if it were an array/Vector
    *p = *(v.p); //And NOT p = v.p. this creates shallow copy
}

Ptr& Ptr::operator= (const Ptr& v) {
    if (this == &v) return *this;
    delete p; //Deallocate old space; Although not needed here since new element will also take the same space
    p = new double{*(v.p)}; //Allocated a pointer, whose value is initialized to *(v.p);
    return *this; //Return self reference
}

Ptr::Ptr(Ptr&& v): p{v.p} { //Basically construct v in location of p, then delete v
    v.p = nullptr;
}

Ptr& Ptr::operator= (Ptr&& v) {
    if (this == &v) return *this;
    delete p; //Deallocate old space
    p = v.p;
    v.p = nullptr;
    return *this;
}

Ptr fill () {
    Ptr res (10.0);
    return res;
}


int main () {
    
    Ptr p(5.0);
    
    cout << "Checking * operator: " << *p << '\n'; //Checking  * operator

    Ptr q;
    if (!q.get_p()) cout << "Default constructor successfully created a null pointer\n"; //Testing default constructor
    else cout << "Default constructor  failed\n";
    
    //Test copy constructor using scope, ie put in braces, DON'T USE DELETE MANUALLY

    Ptr r;
    {
        Ptr temp(7.5);
        r = temp;
    }
    //Temp is destroyed now

    if (r.get_p()) cout << "Value: " << *r << " Copy assignment successful\n";

    Ptr pes = fill();
    if (pes.get_p()) cout << "Move constructor successful, Value: " << *pes << "\n";

    Ptr mes(3);
    mes = fill();
    if (mes.get_p()) cout << "Move assignment succesful, Value: " << *mes << "\n";

    return 0;
}