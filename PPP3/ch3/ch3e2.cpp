/*
Write a program that reads a string from input and then, for each
character read, prints out the character and its integer value on a
line.

*/

#include <iostream>
#include <string>

int main () {
char ch;

for ( ; std :: cin >> ch; ) { //Ctrl + Z + Enter to exit loop
    int num = ch;
    std :: cout << ch << ' ' << num << '\n';

}

return 0;
}