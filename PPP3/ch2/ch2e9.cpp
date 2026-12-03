/*
Write a program that converts spelled-out numbers such as “zero”
and “two” into digits, such as 0 and 2. When the user inputs a
number, the program should print out the corresponding digit. Do it
for the values 0, 1, 2, 3, and 4 and write out not a number I know if the
user enters something that doesn’t correspond, such as stupid
computer!
*/

#include <iostream>

int main () {
int number;
std :: cout << "Enter any number from 0 to 3\n";
std :: cin >> number;

switch (number)
{
case 0: std :: cout << "zero\n";
    break;
case 1: std :: cout << "one\n"; 
    break;
case 2: std :: cout << "two\n";
    break;
case 3: std :: cout << "three\n";
    break;

default: std :: cout << "Not a number I know\n";
    break;
}

return 0;
}