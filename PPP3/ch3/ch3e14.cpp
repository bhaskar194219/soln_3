/*
Write a program that takes an input value n and then finds the first n
primes.

*/

#include <iostream>
#include <vector>

bool is_prime (int n, const std::vector<int> &prime) {
int j;
    for (j = 2; j*j < n; j++) {
        if (n%j == 0)  break;
        }
    if (j*j > n) return true;
    return false; 
}

int main () {
int n;
std :: vector <int> primes;
std :: cout << "Enter number of primes to be found: ";
do {
    std :: cin >> n;
} while ( n <= 0);
int num_primes = 0;

for (int k = 2 ; num_primes < n; k++ ) {
if (is_prime(k, primes)) {
    primes.push_back(k);
    num_primes++;
}


}

for (int x : primes) std :: cout << x << '\n';


return 0;
}