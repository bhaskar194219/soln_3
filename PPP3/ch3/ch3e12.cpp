/*
Create a program to find all the prime numbers between 1 and 100.
One way to do this is to write a function that will check if a number
is prime (i.e., see if the number can be divided by a prime number
smaller than itself) using a vector of primes in order (so that if the
vector is called primes, primes[0]==2, primes[1]==3, primes[2]==5, etc.).
Then write a loop that goes from 1 to 100, checks each number to
see if it is a prime, and stores each prime found in a vector. Write
another loop that lists the primes you found. You might check your
result by comparing your vector of prime numbers with primes.
Consider 2 the first prime.


*/

#include <iostream>
#include <string>
#include <vector>

bool is_prime (int n, const std::vector<int> &prime) {
   /* 
   //Below commented out method is perfectly correct, we will just use different method to adhere to question's instructions
   int j;
    for (j = 2; j*j < n; j++) {
        if (n%j == 0)  break;
        }
    if (j*j > n) return true;
    return false; 
    */

    for (int x : prime) {
        //for 1st number 2, intially vector is empty so this loop is completely skipped, and 2 is pushed into vector
        if (n%x == 0) return false;
    }
    return true;
}

int main () {
std :: vector <int> primes;

for (int i = 2; i <= 100; i++) {
//if prime, do vector pushback
    if (is_prime(i, primes)) primes.push_back(i);
}

for (int prime: primes) 
    std :: cout << prime << '\n';

return 0;
}