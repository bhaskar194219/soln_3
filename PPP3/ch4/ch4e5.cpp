/*
Add to the program so that it can also convert from Kelvin to
Celsius

*/


#include <iostream>
#include <stdexcept>
double temp_conversion (double t1, bool resp)
{   if (((resp == true) && ( t1 < -273.15)) || ( (resp == false) && (t1 < 0) )) {
    throw std::runtime_error("Bad input in temperature\n");
                      }
    return ( (resp) ? (t1 + 273.15) : (t1 - 273.15) ); 

}

int main () 
try{
    std :: cout << "Kelvin to Celsisus(0) or Celsius to Kelvin(1 or non zero)?\n";
    bool resp;
    std :: cin >> resp;
    std :: cout << "Enter temperature\n";
    double t1 = 0;
    std :: cin >> t1;
    double t2 = temp_conversion(t1, resp);
    std :: cout << t2 << '\n' ;
}
catch (std::runtime_error &err) {
    std :: cerr << "Error: " << err.what();
    return -1;

}