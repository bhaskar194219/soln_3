/*
Write versions of the functions from exercise 5, but with a
vector<string>.

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using std::string;

std::vector<string> reverse1 (std::vector<string> v) {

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

void reverse2 (std::vector<string>& v) {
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
    std::vector<string> v = {"Madam","I", "am", "Adam"};
    std::vector<string> v3 = reverse1(v);
    reverse2(v);
    
    std::cout << "reverse1: ";
    for(const string& x:v3) {
        std::cout  << x << ' ';
    }
    std::cout << "\n";
    std::cout << "reverse2: ";
    for(const string& x: v) {
        std::cout << x << ' ';
    }
    return 0;
}