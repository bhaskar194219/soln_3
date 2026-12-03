/*
Go through the chapter and do all Try this exercises that you
haven’t already done.

*/

//tt3
/*
Define an inner_product() that takes two input ranges. Then try the
examples above with your version.
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <concepts>
#include <stdexcept>
#include <map>
#include <ranges>

inline void error (const std::string& s){
    throw std::runtime_error(s);
}

//Input RANGES
template< std::ranges::input_range R1, std::ranges::input_range R2,typename T> //We Don't need ouput iterator for inner producr
T inner_product(R1 r1, R2 r2, T init) { //Can do R1&& r1, R2&& r2 to avoid copying (it will move)
    auto r1_start = std::begin(r1);
    auto r1_end = std::end(r1);
    auto r2_start = std::begin(r2);
    auto r2_end = std::end(r2);

    while (r1_start != r1_end) {
        init = init + (*r1_start)*(*r2_start);
        r1_start++;
        r2_start++;
    }
    return init;
}


int main () {
        
    std::map<std::string,double> dow_weight = { // Dow (symbol,weight)
        {"MMM", 2.41},
        {"AAPL",2.84},
        {"MSFT",4.88},
        // ...
    };

    std::map<std::string,double> dow_price = { // Dow Jones Industrial index (symbol,price)
        // for up-to-date quotes see www.djindexes.co
        {"MMM",104.48},
        {"AAPL",165.02},
        {"MSFT",285.76},
        // ...
    };

    double dji_index = inner_product( // multiply (weight,value) pairs and add
    dow_price | std::views::values,  //Use views::values to pass ONLY the doubles to inner_product
    dow_weight | std::views::values,
    0.0
    );

    std::cout << "DJI value " << dji_index << '\n';

}