/*
Write a program that converts from Celsius to Fahrenheit and from
Fahrenheit to Celsius. Use estimation (§4.7.1) to see if your results
are plausible.

*/


#include <iostream>
#include <stdexcept>
double temp_conversion (double t1, bool resp)
{   if (((resp == false) && ( t1 < ((-273.15)*(1.8) + 32))) || ( (resp == true) && (t1 < -273.15) )) {
    throw std::runtime_error("Bad input in temperature\n");
                      }
    return ( (resp) ? ((t1)*(1.8) + 32) : (((t1 - 32)*5)/9) ); 

}

int main () 
try{
    std :: cout << "Fahrenheit to Celsisus(0) or Celsius to Fahrenheit(1)?\n";
    int resp;
    std :: cin >> resp;
    if (!std::cin) throw std::runtime_error ("Bad input\n");
    if (resp != 0 && resp != 1) throw std::runtime_error ("Bad input\n");
    std :: cout << "Enter temperature\n";
    double t1 = 0;
    std :: cin >> t1;
        if (!std::cin) throw std::runtime_error ("Bad input\n");

    double t2 = temp_conversion(t1, resp);
    std :: cout << t2 << '\n' ;
}
catch (std::runtime_error &err) {
    std :: cerr << "Error: " << err.what();
    return -1;

}