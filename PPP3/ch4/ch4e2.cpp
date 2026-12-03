/*
The following program takes in a temperature value in Celsius and
converts it to Kelvin. This code has many errors in it. Find the
errors, list them, and correct the code.

double ctok(double c) // converts Celsius to Kelvin
{
int k = c + 273.25;
return int
}
int main()
{
double c = 0; // declare input variable
cin >> d; // retrieve temperature to input variable
double k = ctok("c"); // convert temperature
Cout << k << '/n' ; // print out temperature
}

*/

#include <iostream>

double ctok (double c)
{
    double k = c + 273.15;
    return k;
}

int main () {
    double c = 0;
    std :: cin >> c;
    double k = ctok(c);
    std :: cout << k << '\n' ;
}