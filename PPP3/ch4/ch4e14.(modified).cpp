/*
Read (day-of-the-week,value) pairs from standard input. For
example:

Tuesday 23 Friday 56 Tuesday −3 Thursday 99
Collect all the values for each day of the week.
Write out the values of the seven day-of-the-week vectors. Print out
the sum of the values in each vector. Ignore illegal days of the week,
such as Funday, but accept common synonyms such as Mon and
monday. Write out the number of rejected values.

Note: not strictly following this, wanted to try pairs

*/

#include <iostream>
#include <utility>
#include <vector>
#include <string>
#include <stdexcept>


void error (const std::string &s) {
    throw std::runtime_error(s);
}

int main ()
try {
int sum = 0;
int rej_values = 0;
std::vector<std::pair<std::string, int>> pairs;

for (;;) {
std::string day;
int value;

std::cin >> day;
if (!std::cin) error("Bad input\n");
if (day == "quit" || day == "Quit") break;


std::cin >> value;
if (!std::cin) error("Bad input\n");

if (
    day != "monday" && day != "Monday" && day != "Mon" && day != "mon" &&
    day != "tuesday" && day != "Tuesday" && day != "Tue" && day != "tue" &&
    day != "wednesday" && day != "Wednesday" && day != "Wed" && day != "wed" &&
    day != "thursday" && day != "Thursday" && day != "Thurs" && day != "thurs" &&
    day != "friday" && day != "Friday" && day != "Fri" && day != "fri"   &&
    day != "saturday" && day != "Saturday" && day != "Sat" && day != "sat" &&
    day != "sunday" && day != "Sunday" && day != "Sun" && day != "sun" &&
    day != "quit" && day != "Quit"  
)
{rej_values++; continue;}


sum += value;

pairs.push_back({day, value});

}
std::cout << "Sum: " << sum;

return 0;
}

catch (std::runtime_error &e) {
    std::cerr << "Error: " << e.what();
    return -1;
}

catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}