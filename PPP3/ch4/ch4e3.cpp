/*
Absolute zero is the lowest temperature that can be reached; it is
-273.15C, or 0K. The above program, even when corrected, will
produce erroneous results when given a temperature below this.
Place a check in the main program that will produce an error if a
temperature is given below -273.15C.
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
    if (k >= 0) {
    std :: cout << k << '\n' ;
    return 0;
    }
    else {
        std :: cout << "Error: invalid input\n";
        return -1;
    }
}