/*
Implement leapyear(int).

*/

#include <iostream>

bool leapyear(int n) {
    return (n%400 == 0 || (n%4 == 0 && n%100 != 0));
}

int main () {
    return 0;
}