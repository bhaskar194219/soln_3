/*
In the drill, you wrote a program that, given a series of numbers,
found the max and min of that series. The number that appears the
most times in a sequence is called the mode. Create a program that
finds the mode of a set of positive integers.

*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>

int is_seen (double k, const std :: vector <double> &numbers ) {
int i = 0;
    for ( ; i < numbers.size(); i++) {
        if (numbers[i] == k) return i;
    }
return -1;
}

int main () {
double max = std::numeric_limits<double>::lowest(), min = std::numeric_limits<double>::max();

std :: vector <double> numbers, numcopy;
std :: cout << "Enter a series of numbers: \n";
for (double n ; std :: cin >> n ; ) {
    if (n > max) max = n;
    if (n < min) min = n;
    int check = is_seen(n, numbers);
    if (check == -1) //lets not make it bool, it will return position of it if seen, else return 0, will make another same vector, same size, initialize to 0, then uh add +1 to that position each time round
        {numbers.push_back(n); //if seen then no pushback !!!!!!!, just add +1 to its copy in other vector
        numcopy.push_back(1);
        } 
    else { 
        int position = check;
        numcopy[position]++;

     }

    }
int max_position;
max = std::numeric_limits<double>::lowest();
if (numbers.size() == 0) return -1;

for (int i = 0; i < numbers.size(); i++) {
    if (numcopy[i] > max) { max = numcopy[i]; max_position = i; }
    
}
int num = -1;
for ( int k : numcopy) {
    if (k>1) {
        num = k;
        break;
     }
}
if ( num == -1) {
    std :: cout << "Unique numbers, no mode\n";
    return 0;
}

 std :: cout << "The mode is " << numbers[max_position] << '\n';


return 0;
}