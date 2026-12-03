/*
Write a program that reads characters from cin into an array that you
allocate on the free store. Read individual characters until an
exclamation mark (!) is entered. Do not use a std::string. Do not
worry about memory exhaustion.

*/

#include <iostream>
using std::cin;

int main () {
    char *ch = new char[1];
    cin >> *ch;
    int sz;

    for (int i = 0; *(ch + i) != '!'; i++) {
        char *copy = new char[i+2]; //copy big enough for old chars + new;
        
        for (int j = 0; j <= i; j++) { //copy existing chars
            copy[j] = *(ch + j);
        } 

        cin.get(*(copy + i + 1)); //read new char directly in copy

        delete[] ch;

        ch = copy; //Now ch points to copy, so copy is now the new array

        sz = i + 1;
    }

/* A bit lenghty, but works
    for ( int i = 0; *(ch+i) != '!'; i++) {

        char *copy = new char[i + 1];

        for (int j = 0; j <= i; j++) {
            copy[j] = *(ch + j);
        } 
        //We are making a copy of ch. Because we intend to delete ch, can't do char* copy =  ch; because this will point to the same memory as ch
        delete[] ch;
        ch = new char[i+2];
        for (int j = 0; j <= i;  j++) {
            ch[j] = copy[j];
        }
        delete[] copy;
        cin.get(*(ch + i + 1));
        sz = i + 1;
    }
    */
    
    ch[sz] = '\0'; //null terminator
    std::cout << ch;

    delete[] ch;
    return 0;
}