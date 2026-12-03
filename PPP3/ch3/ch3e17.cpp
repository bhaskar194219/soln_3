/*
Write a program to solve quadratic equations. A quadratic equation
is of the form ax^2 + bx + c = 0. If you don’t know the formula for
solving such an expression, do some research. Remember,
researching how to solve a problem is often necessary before a
programmer can teach the computer how to solve it. Use doubles for
the user inputs for a, b, and c. Since there are two solutions to a
quadratic equation, output both x1 and x2.

*/

#include <iostream>
#include <vector>
#include <string>
#include <cmath>

int main () {
std :: cout << "\nEnter a quadratic eqn coefficients a, b, c: \n";

double a, b, c, x1 = 0, x2 = 0, x = 0, y = 0, discr;
do {
std :: cin >> a;} while (a == 0);
std :: cin >> b >> c;

discr = ( b*b - 4*a*c);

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
    x = (-b)/(2*a);
    y = (std::sqrt(-discr))/(2*a);
    if (y > 0){
    std :: cout << "Solutions: " << x << " + " << y << "i & " << x << " - " <<y <<"i\n";}
    else std :: cout << "Solutions: " << x << " " << y << "i & " << x << " " <<-y <<"i\n";
}
return 0;
}