/*
Get this little example to work. Then add a few companies of your
own choice, with weights of your choice.

*/

#include <iostream>
#include <string>
#include <vector>
#include <map>

using std::map;
using std::string;
using std::vector;

int main () {
    map<string, double> dow_price = {
        {"MMM", 104.48},
        {"AAPL", 165.02},
        {"MSFT", 285.76},
        {"TSL", 325.54}
    };

    map<string, double> dow_weight = {
        {"MMM", 2.41},
        {"AAPL", 2.84},
        {"MSFT", 4.88},
        {"TSL", 5.99}
    };

    map<string, string> dow_name = {
        {"MMM", "3M"},
        {"AAPL", "Apple"},
        {"MSFT", "Microsoft"},
        {"TSL", "Tesla"}
    };

    for (const auto& [symbol, name]: dow_name) {
        std::cout << symbol << ' ' << name << '\n';
    }
    
    std::cout << '\n';

    for (const auto& [symbol, price]: dow_price) {
        std::cout << symbol << ' ' << price << '\n';
    }

    return 0;
}