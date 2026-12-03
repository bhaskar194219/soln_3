/*
Write two functions that reverse the order of elements in a
vector<int>. For example, 1, 3, 5, 7, 9 becomes 9, 7, 5, 3, 1. The first
reverse function should produce a new vector with the reversed
sequence, leaving its original vector unchanged. The other reverse
function should reverse the elements of its vector without using any
other vectors (hint: swap).

*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

std::vector<int> reverse1 (std::vector<int> v) {

    if (v.size() == 0) {
    std::cout << "Empty vector\n";
    return v;

}

int start = 0, end = v.size() - 1;


for( ; start < end; start++, end-- ) {
    std::swap(v[start], v[end]);
}
return v;

}

void reverse2 (std::vector<int>& v) {
if (v.size() == 0) {
    std::cout << "Empty vector\n";
    return;
}
int start = 0, end = v.size() - 1;


for( ; start < end; start++, end-- ) {
    std::swap(v[start], v[end]);
}
return;
}

int main () {
    std::vector<int> v = {1, 2, 3, 4, 5};
    std::vector<int> v3 = reverse1(v);
    reverse2(v);
    
    std::cout << "reverse1: ";
    for(int x:v3) {
        std::cout  << x << ' ';
    }
    std::cout << "\n";
    std::cout << "reverse2: ";
    for(int x: v) {
        std::cout << x << ' ';
    }
    return 0;
}