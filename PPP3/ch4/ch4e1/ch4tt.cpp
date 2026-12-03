/*
trying new concepts

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

void error (std::string s) {
    throw std::runtime_error (s);
}

void expect (bool cond, std::string s) {
 if (!cond) throw std::runtime_error(s);

}

bool is_positive (int n) {
    if (n > 0) return true;
    else return false;
}

int area (int len, int wid) {
   
    return len*wid;
}

int main ()
try {
    int a = area(5, -4);
    std :: vector <int> v  = {0, 1, 2, 3, 4};
    std :: cout << v.at(2);


    expect([&] {return (a > 0);} (), "bad argument"); //if we use lambda, we need to immediately invoke it
    return 0;
}
catch (std::runtime_error & bad) {
    std :: cerr << "Oops, error: " << bad.what() ;
    return -1;

}
catch (...) {
    //this will catch all other thrown exxceptions, here it will catch out_of_range exception
    std :: cerr << "Oops, unknown error";
    return -2;
}