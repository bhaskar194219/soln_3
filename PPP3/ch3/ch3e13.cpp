/*
Create a program to find all the prime numbers between 1 and 100.
There is a classic method for doing this, called the “Sieve of
Eratosthenes.” If you don’t know that method, get on the Web and
look it up. Write your program using this method.

*/

#include <iostream>
#include <vector>
#include <string>

int main () {
std :: vector <bool> primes(101, true);

primes[0] = false;
primes[1] = false;

for (int p = 2; p*p <= 100; p++) 
    {
    for (int i = p; p*i <= 100; i++ ) {
        primes[i*p] = false;
    } 
    }

for (int j = 0; j <= 100; j++ ) {
if (primes[j]) std :: cout << j << '\n';

}

return 0;
}