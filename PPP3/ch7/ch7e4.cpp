/*
An int can hold integers only up to a maximum number. Find an
approximation of that maximum number by using fibonacci().

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>



inline void error (const std::string &s) {

    throw std::runtime_error(s);

}

void print (const std::string s, std::vector<int> v) {
    std::cout << "Output label: " << s << '\n';
    for (int &x: v) {
        
        std::cout << x << ' ';
    }
}

void fibonacci (int x, int y, std::vector<int>& v, int n) {
    if (v.size() != 0) error("Non empty vector\n");
    v.push_back(x);
    v.push_back(y);
    
    for(int i = 2; i <= n; i++) {
        if (v[i-1] + v[i-2] < 0) {
            std::cout << "Approx max value is: " << v[i-1] << '\n';
            return;
        }
       
        v.push_back(v[i-1] + v[i-2]);
    }
}

int main () {
std::vector<int> v;
fibonacci(1, 1, v, 400);
print("fibonacci", v);



return 0;
}