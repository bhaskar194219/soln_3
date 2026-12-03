/*
Consider the memory layout in §15.4. Write a program that tells the
1. Order in which static storage, the stack, and the free store are laid out in memory. 
2. In which direction does the stack grow: upward toward higher addresses or downward toward lower addresses? 
3. In an array on the free store, are elements with higher indices allocated at higher or lower addresses?

*/

#include <iostream>
#include <vector>

using std::vector;
using std::cout;

int static_var = 23;

int main () {
    //Heap, is from "new", static stores global variables, Stack stores local variables
    int stack_var[2]; //array, will do here
    int *heap_var  = new int[2];
    int local1 = 1;
    int local2 = 2;
    
    if (&static_var > heap_var && &static_var > stack_var) {
        cout << "Static is on top\n";
        if (heap_var > stack_var) cout << "Then free store below it, and stack lowest\n";
        else cout << "Then stack below it, and free store lowest\n";
    }
    else if (heap_var > stack_var && heap_var > &static_var) {
        cout << "Free store is on top\n";
        if (stack_var > &static_var) cout << "Then stack below it,  and static lowest\n";
        else cout << "Then static below it, and stack lowest\n";
    }
    else {
        cout << "Stack is on top\n";
        if (&static_var > heap_var) cout << "Then static, and free store lowest\n";
        else cout << "Then free store, and static lowest\n";
    }

    //Need to compare to separate local variables for stack, and not 2 members of array, since higher indice, higher address in array
    if (&local2 > &local1) cout << "\nStack grows upwards\n";
    else cout << "\nStack grows downwards\n";

    if (&heap_var[1] > &heap_var[0]) cout << "\nElements with higher indices are stored at higher addresses\n";
    else cout << "\nElements with higher indices are stored at lower addresses\n";
     

    delete[] heap_var;    
    return 0;
}