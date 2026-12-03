/*
Go through this drill step by step. Do not try to speed up by skipping steps. Test each step by entering at least three pairs of
values – more values would be better.
[1] Write a program that consists of a while-loop that (each time around the loop) reads in two ints and then prints them. Exit the
program when a terminating '|' is entered.
[2] Change the program to write out the smaller value is: followed by the smaller of the numbers and the larger value is: followed
by the larger value.
[3] Augment the program so that it writes the line the numbers are equal (only) if they are equal.
[4] Change the program so that it uses doubles instead of ints.
[5] Change the program so that it writes out the numbers are almost equal after writing out which is the larger and the smaller 
if the two numbers differ by less than 1.0/100.
[6] Now change the body of the loop so that it reads just one double each time around. Define two variables to keep track of 
which is the smallest and which is the largest value you have seen so far. Each time through the loop write out the value entered.
If it’s the smallest so far, write the smallest so far after the number. If it is the largest so far, write the largest so far 
after the number.
[7] Add a unit to each double entered; that is, enter values such as 10cm, 2.5in, 5ft, or 3.33m. Accept the four units: cm, m, in,
ft. Assume conversion factors 1m==100cm, 1in==2.54cm, 1ft==12in. Read the unit indicator into a string. You may consider 12 m 
(with a space between the number and the unit) equivalent to 12m (without a space).
[8] Reject values without units or with “illegal” representations of units, such as y, yard, meter, km, and gallons.
[9] Keep track of the sum of values entered (as well as the smallest and the largest) and the number of values entered. When the 
loop ends, print the smallest, the largest, the number of values, and the sum of values. Note that to keep the sum, you have to 
decide on a unit to use for that sum; use meters.
[10] Keep all the values entered (converted into meters) in a vector. At the end, write out those values.
[11] Before writing out the values from the vector, sort them (that’ll make them come out in increasing order).
*/
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

int main () {
std :: string unit;

double a = 0, max = std::numeric_limits<double>::lowest(), min = std::numeric_limits<double>::max(), sum = 0;

std :: vector <double> numbers;

while (true) {
std :: cout << "\nEnter a number with unit (cm, m, in, ft): \n";
if ((std :: cin >> a >> unit) && (unit == "cm" || unit == "m" || unit == "in" || unit == "ft" ) ) {
    std :: cout << "Value entered: " << a << ' ' << unit << '\n';

    //converting all to m

    if (unit == "cm") a *= 0.01;
    else if (unit == "in") a *= 2.54*0.01;
    else if (unit == "ft") a *= 2.54*12*0.01;

    if (a > max) { 
        max = a; 
        std :: cout << a << " is the largest so far\n";
     }
    if (a < min) {
        min = a;
        std:: cout << a << " is the smallest so far\n";
    } 

    sum += a;
    
    numbers.push_back(a);
}
else {
    std :: cout << "Illegal input, ending loop\n\n"
                << "Smallest value is: " <<min << " m\n"
                << "Largest value is: " <<max << " m\n"
                << "Number of values is: " <<numbers.size() << "\n"
                << "Sum of values is: " <<sum << " m\n";


   // std::ranges::sort(numbers); //THIS IS CORRECT, its a bug that red line, code runs and compiles perfectly
    std :: sort(numbers.begin(), numbers.end());

    for (double x : numbers) {
        std :: cout << x <<'\n';
    }

    break;
}

}

return 0;
}




/*for parts 1 to 5



double absolute (double a, double b) {
return ((a-b) > 0) ? (a-b) : b-a;
}

int main () {
double a= 0, b = 0;

while (true) {
std :: cout << "\nEnter two numbers\n";
    if (std :: cin >> a >> b) {
        if (a == '|' || b == '|') 
            break;    
        std :: cout << a <<' ' << b << '\n'; //ie if n is read successfully and n!= '|';
        //be careful with ? : statements, due to operator precedence, always use parentheses
        std :: cout << "The smaller value is: " << ((a>b) ? b : a) <<'\n' << "The larger value is: " << ((a<b) ? b : a) << '\n';
        if (a == b) std:: cout << "The numbers are equal\n";
        else if (absolute(a, b) < 0.01) std:: cout << "The numbers are almost equal\n";

    }
    else break;


}

return 0;
}
*/
