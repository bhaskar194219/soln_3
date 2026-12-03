/*
Do exercise 3 again, but this time handle the error inside ctok().
*/


#include <iostream>
#include <stdexcept>
double ctok (double c)
{   if ( c < -273.15) {
    throw std::runtime_error("Bad input in celsius\n");
}
    double k = c + 273.15;
    return k;
}

int main () 
try{
    double c = 0;
    std :: cin >> c;
    double k = ctok(c);
    std :: cout << k << '\n' ;
}
catch (std::runtime_error &err) {
    std :: cerr << "Error: " << err.what();
    return -1;

}