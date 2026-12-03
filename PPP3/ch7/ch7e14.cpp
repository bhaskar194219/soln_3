/*
Can we declare a non-reference function argument const (e.g., void
f(const int);)? What might that mean? Why might we want to do that?
Why don’t people do that often? Try it; write a couple of small
programs to see what works.

*/

/*
Yes, we can declare a non-refernce function argument const
It means what we are passing is a constant and cannot be changed, not even what is passed by value
We don't use it often because if it is passed by value, we can't change the actual argument anyways, const or not, and 
for what its needed for, we could just as well pass by const reference
*/
#include <iostream>

void f(const int a) {
    std::cout << a << '\n';
}

int main () {
    int a = 8;
    f(8);
    return 0;
}