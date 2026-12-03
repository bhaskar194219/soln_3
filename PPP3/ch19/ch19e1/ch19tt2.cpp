/*
Write a function void copy(int* f1, int* e1, int* f2) that copies the
elements of an array of ints defined by [f1:e1) into another [f2:f2+
(e1−f1)). Use only the iterator operations mentioned above (not
subscripting).
//ie using pointers
*/

#include <iostream>

void copy(int* f1, int*e1, int* f2) {
    int* p = f1;
    for (int* q = f2 ; p < e1 && q < f2 + (e1 - f1) ; p++, q++) {
        *q = *p;
    }
}


//other tt's done elsewhere