/*
This drill has two parts. The first exercises/builds your understanding of
free-store-allocated arrays and contrasts arrays with vectors:
[1] Allocate an array of ten ints on the free store using new.
[2] Print the values of the ten ints to cout.
[3] Deallocate the array (using delete[]).
[4] Write a function print_array(ostream& os, int* a, int n) that prints out
the values of a (assumed to have n elements) to os.
[5] Allocate an array of ten ints on the free store; initialize it with the
values 100, 101, 102, etc.; and print out its values.
[6] Allocate an array of 11 ints on the free store; initialize it with the
values 100, 101, 102, etc.; and print out its values.
[7] Allocate an array of 20 ints on the free store; initialize it with the
values 100, 101, 102, etc.; and print out its values.
[8] Did you remember to delete the arrays? (If not, do it.)
[9] Do 5, 6, and 7 using a vector instead of an array and a print_vector()
instead of print_array().

The second part focuses on pointers and their relation to arrays. Use
print_array():
[1] Allocate an int, initialize it to 7, and assign its address to a
variable p1.
[2] Print out the value of p1 and of the int it points to.
[3] Allocate an array of seven ints; initialize it to 1, 2, 4, 8, etc.; and
assign its address to a variable p2.
[4] Print out the value of p2 and of the array it points to.
[5] Declare an int* called p3 and initialize it with p2.
[6] Assign p1 to p2.
[7] Assign p3 to p2.
[8] Print out the values of p1 and p2 and of what they point to.
[9] Deallocate all the memory you allocated from the free store.
[10] Allocate an array of ten ints; initialize it to 1, 2, 4, 8, etc.; and
assign its address to p1.
[11] Allocate an array of ten ints, and assign its address to a variable
p2.
[12] Copy the values from the array pointed to by p1 into the array
pointed to by p2.
[13] Repeat 10–12 using a vector rather than an array.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using std::cout;
using std::cin;
using std::string;
using std::vector;

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

void print_array (std::ostream& os, int* a, int n) {
    //a has n elements, basically its an array, this is a standard way to pass an array like this in C
    for (int *p = a; p < a + n; p++) {
        os << *p << ' ';
    }
    cout << '\n';
    return;
}

void print_vector (std::ostream& os,  const vector<int>& v) {
    for (int i: v) {
        os << i << ' ';
    }
    os << '\n';
    return;
}

int main () 
try {
    int* p = new int[20];
    for (int i = 0; i  < 20; i++) {
        p[i] = 100 + i;
    }
    print_array(cout, p, 20);
    delete[] p;

    vector<int> v(20, 42); //Don't do vector<int> v [20], this creates a C style ARRAY, vector is (), which initializes  every element to 0
    // (20, 42) creates a vector of 20, each element initialized to 42
    
    print_vector(cout, v);
    
    int* p1 = new int{7};
    cout << "Address stored in p1: " <<  p1 << ' ' << *p1 << '\n'; //Printing p1 prints the address of the location where p1 points to, in hexadecimal

    int* p2 = new int[7] {1, 2, 4, 8, 16, 32, 64};
    cout << "Address stored in p2: " << p2 << ' ' << '\n';
    print_array(cout, p2, 7);
    int* p3 = p2;
    delete p1;
    p1 = p2;
    p3 = p2;
    cout << "p1: " << p1 << '\n'; //p1 and p2 point to the same thing
    print_array(cout, p1, 7);
    cout << "p2: " << p2 << '\n'; 
    print_array(cout, p2, 7);

    p1 = new int[10] {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};
    p2 = new int[10];

    //copy values of p1 into p2;
    for (int j  = 0, *z = p2; j < 10; j++ ) {
        *(z++) = p1[j];
    }

    cout << "p1: " << p1 << '\n'; 
    print_array(cout, p1, 10);
    cout << "p2: " << p2 << '\n'; 
    print_array(cout, p2, 10);

    vector<int> v1(10, 1);
    for (int j = 0; j < 10; j++) {
       if (j != 0) v1[j] *= 2*v1[j-1];
    }
    vector<int> v2(10);
    v2 = v1;

    cout << "v1: \n";
    print_vector(cout, v1);

    cout << "v2: \n";
    print_vector(cout, v2);


    delete[] p3;
    delete[] p1;
    delete[] p2;
    return 0;
}

catch (std::runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}