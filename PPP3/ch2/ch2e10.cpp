/*
Write a program that takes an operation followed by two operands
and outputs the result. For example:
+ 100 3.14
* 45
Read the operation into a string called operation and use an if statement
to figure out which operation the user wants, for
example, if (operation=="+"). Read the operands into variables of type
double. Implement this for operations called +, −, *, /, plus, minus,
mul, and div with their obvious meanings.

*/

#include <iostream>

int main () {
char oprtr;
double op1, op2;

std :: cout << "Enter operator then 2 operands\n";
std :: cin >> oprtr >> op1 >> op2;

switch (oprtr) {
case '+' : std::cout << op1+op2; break;
case '-': std::cout << op1-op2; break;
case '*': std :: cout << op1*op2; break;
case '/': std :: cout << op1/op2; break;
}
return 0;
}