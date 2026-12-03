/*
Write a program in C++ that converts from miles to kilometers.
Your program should have a reasonable prompt for the user to enter a number of miles. Hint: A mile is1.609 kilometers.
*/

#include <iostream>

int main () {
double miles;

std :: cout << "Enter distance in miles: ";
std :: cin >> miles;

std :: cout << "Equivalent distance in kilometres: " << miles*1.609;


return 0;
}