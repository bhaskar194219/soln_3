/*
Which way does the stack grow: up (toward higher addresses) or
down (toward lower addresses)? Which way does the free store
initially grow (that is, before you use delete)? Write a program to
determine the answers.

*/

#include <iostream>

int main () {
    int local1 = 1;
    int local2 = 2;
    //Local variables are stored in stack (global in static, and allocated memory ones from free store)

    if (&local1 > &local2) std::cout << "Stack grows downwards\n";
    else std::cout << "Stack grows upwards\n";
    int *var1 = new int;
    int *var2 = new int;

    if (var1 > var2) std::cout << "Free store grows downwards\n";
    else std::cout << "Free store upwards\n";

    delete var1;
    delete var2;
    return 0;
}