/*
tt1
Make a version of this Vector that is complete enough to compile and
see what error message your compiler produces for v[3]=x;.

*/

/*
error: lvalue required as left operand of assignment
*/

/*
#include <iostream>

class Vector { // a very simplified vector of doubles
public:
Vector(int s) :sz{s}, elem{new double[s]} { // } // constructor
~Vector() { delete[] elem; } // destructor
int size() const { return sz; } // the current s
double get(int n) const { return elem[n]; } // access: read
void set(int n, double v) { elem[n]=v; } // access: write
double operator[](int n) { return elem[n]; } // return element

private:
int sz; // the size
double* elem; // a pointer to the elements
};



int main () {
    Vector v(10);
    double x = v[2]; // fine
    v[3] = x; // error: v[3] is not an lvalue (§3.3)
    return 0;
}


*/

/*
tt2
Try executing that. Then remove the move operations and run it again.
The compilers can be very clever at avoiding unnecessary copies. We
really mean it: do run this example and try to explain the result. If you
do, you’ll understand most of what there is to know about construction
and destruction of objects

*/

#include <iostream>
#include <vector>
#include <string>

using std::cout;
using std::string;
using std::vector;
using std::cin;

struct X { // simple test class
    int val;
    void out(const string& s, int nv) 
        { cout << this << "->" << s << ": " << val << "(" << nv << ")\n";} //Basically says-: (current) -> (string): (value) (nv);

    X(){ 
        out("X()",0); val=0; } // default constructor, will print, (pointer to self/this) -> X(): 0 (0)

    X(int x) 
    { out( "X(int)",x); //ignore these "out", they are just for reference
      val=x; } 

    X(const X& x){ // copy constructor
        out("X(X&) ",x.val); 
        val=x.val; } 

    X(X&& x){ // move constructor
        out("X(X&&) ",x.val); 
        val=x.val; 
        x.val=0; } 

    X& operator=(const X& x) { 
        out("X copy assignment",x.val); 
        val=x.val; 
        return *this;}

    X& operator=(X&& x) { 
        out("X move assignment",x.val); 
        val=x.val; x.val= 0; 
        return *this; }

    ~X() { 
        out("~X()",0); } // destructor

};

X glob {2}; // a global variable

X copy(X a) { 
    cout << "copy()\n"; return a; }

X copy2(X a) { 
    cout << "copy2()\n"; 
    X aa = a; 
    return aa; }

X& ref_to(X & a) { 
    cout << "ref_to()\n"; 
    return a; }

X* make(int i) { 
    cout << "make()\n"; 
    X a(i); 
    return new X(a); }

struct XX { X a; X b; }; // members

int main()
{
    X loc {4}; // local variable

    X loc2 {loc}; // copy construction

    loc = X{5}; // copy assignment

    loc2 = copy(loc); // call by value and return

    loc2 = copy2(loc);

    X loc3 {6};

    X& r = ref_to(loc); // call by reference and return

    delete make(7);
    delete make(8);

    vector<X> v(4); // default values

    XX loc4;

    X* p = new X{9}; // an X on the free store

    delete p;

    X* pp = new X[5]; // an array of Xs on the free store

    delete[] pp;
}