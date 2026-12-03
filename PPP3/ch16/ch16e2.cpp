/*
Write a function, char* str_dup(const char*), that copies a C-style
string into memory it allocates on the free store. Do not use any
standard-library function.

*/

#include <iostream>

char* str_dup(const char* sent) {

    //Determine its length, then allocate memory, then copy it
    int len = 0;
    for (  ; sent[len] != '\0'; len++) { }
    char* copy = new char[len+1];
    for (int i = 0; i <=len; i++) {
        copy[i] = sent[i];
    }
    return copy;
}