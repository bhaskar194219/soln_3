/*
Quadratic equations are of the form a*x2 + b*x + c = 0. To solve
these, one uses the quadratic formula: (-b +(or -) sqroot(b^2 - 4*a*c))/(2*a). There
is a problem, though: if b^2- 4ac is less than zero, then it will fail.
Write a program that can calculate x for a quadratic equation. Create
a function that prints out the roots of a quadratic equation, given a,
b, c. When the program detects an equation with no real roots, have
it print out a message. How do you know that your results are
plausible? Can you check that they are correct?

*/


#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>

void error (const std::string &s) {
    throw std :: runtime_error (s);
}

void calculate (double a, double b, double c) {
double  x1 = 0, x2 = 0, x = 0, y = 0;  
double discr = ( b*b - 4*a*c);

if (discr > 0) {
    x1 = (-b + std :: sqrt(discr))/(2*a);
    x2 = (-b - std :: sqrt(discr))/(2*a);
    std :: cout << "Solutions: " << x1 << ' ' << x2 << '\n';
    
}

else if (discr == 0) {
    x = (-b)/(2*a);
    std :: cout << "Solution: " << x << '\n';
}

else {
    //else complex numbers
    std :: cout << "Non real roots\n";
    x = (-b)/(2*a);
    y = (std::sqrt(-discr))/(2*a);
    if (y > 0){
    std :: cout << "Solutions: " << x << " + " << y << "i & " << x << " - " <<y <<"i\n";}
    else std :: cout << "Solutions: " << x << " " << y << "i & " << x << " " <<-y <<"i\n";
}
}

int main () 
try {
std :: cout << "\nEnter a quadratic eqn coefficients a, b, c: \n";
std :: string err_msg = "Bad input\n";
double a, b, c;
do {
std :: cin >> a;
if (!std::cin) error(err_msg);
} while (a == 0);
std :: cin >> b;
if (!std::cin) error(err_msg);
std :: cin >> c;
if (!std::cin) error(err_msg);

calculate (a, b, c);

return 0;
}

catch (std :: runtime_error &e) {
 std :: cerr << "Error: " << e.what();

}