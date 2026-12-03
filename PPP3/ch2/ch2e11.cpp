/*
Write a program that prompts the user to enter some number of
pennies (1-cent coins), nickels (5-cent coins), dimes (10-cent
coins), quarters (25-cent coins), half dollars (50-cent coins), and
one-dollar coins (100-cent coins). Query the user separately for the
number of each size coin, e.g., “How many pennies do you have?”
Then your program should print out something like this:
You have 23 pennies.
You have 17 nickels.
You have 14 dimes.
You have 7 quarters.
You have 3 half dollars.
The value of all of your coins is 573 cents.
Make some improvements: if only one of a coin is reported, make
the output grammatically correct, e.g., 14 dimes and 1 dime (not 1
dimes). Also, report the sum in dollars and cents, i.e., .73 instead of
573 cents.

*/

#include <iostream>

int main () {
int pennies = 0, nickels = 0, dimes = 0, quarters = 0, half_dollars = 0, one_dollar = 0;
do {
std :: cout << "\nHow many pennies do you have? ";
std :: cin >> pennies; } while (pennies < 0);

do {
std :: cout << "\nHow many nickels do you have? ";
std :: cin >> nickels;} while (nickels < 0);

do {
std :: cout << "\nHow many dimes do you have? ";
std :: cin >> dimes;} while (dimes < 0);

do {
std :: cout << "\nHow many quarters do you have? ";
std :: cin >> quarters;} while (quarters < 0);

do {
std :: cout << "\nHow many half dollars do you have? ";
std :: cin >> half_dollars;} while (half_dollars < 0);

do {
std :: cout << "\nHow many one dollar(s) do you have? ";
std :: cin >> one_dollar;} while (one_dollar < 0);

if (pennies == 1) std :: cout << "\nYou have 1 penny";
else std :: cout << "\nYou have " <<pennies <<" pennies";

if (nickels == 1) std :: cout << "\nYou have 1 nickel";
else std :: cout << "\nYou have " <<nickels <<" nickels";

if (dimes == 1) std :: cout << "\nYou have 1 dime";
else std :: cout << "\nYou have " <<dimes <<" dimes";

if (quarters == 1) std :: cout << "\nYou have 1 quarter";
else std :: cout << "\nYou have " <<quarters <<" quarters";

if (half_dollars == 1) std :: cout << "\nYou have 1 half dollar";
else std :: cout << "\nYou have " <<half_dollars <<" half dollars";

if (one_dollar == 1) std :: cout << "\nYou have 1 dollar";
else std :: cout << "\nYou have " <<one_dollar <<" dollars";

int value = pennies*1 + nickels*5 + dimes*10 + quarters*25 + half_dollars*50 + one_dollar*100;
std :: cout << "\nThe value of all of your coins is " <<value/100 << " dollars and " <<value%100 << " cents.";

return 0;
}