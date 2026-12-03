/*
If we define the median of a sequence as “a number so that exactly
as many elements come before it in the sequence as come after it,”
fix the program in §3.6.3 so that it always prints out a median. Hint:
A median need not be an element of the sequence.

*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main () {
std :: vector <double> temps;
for (double temp; std :: cin >> temp; ) 
    temps.push_back(temp);

double sum = 0;
for (double x: temps)
    sum += x;
std :: cout << "Average temperature: " <<sum/temps.size() << '\n';

std :: sort(temps.begin(), temps.end()); //can also use std::range::sort(temps); it will show red line here but it will compile and run well
//if even, avg of half ones, if odd , directly size+1/2,  
if ( temps.size() != 0 && temps.size() % 2 == 1) std :: cout << "Median is: " << temps[(temps.size() - 1)/2] << '\n';
else if (temps.size() != 0) std :: cout << "Median is: " << (temps[temps.size()/2] + temps[temps.size()/2 - 1])/2; 

return 0;
}