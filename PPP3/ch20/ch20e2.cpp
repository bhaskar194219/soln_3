/*
In the Fruit example (§20.5), we copy Fruits into the set. What if we
didn’t want to copy the Fruits? We could have a set<Fruit*> instead.
However, to do that, we’d have to define a comparison operation
for that set. Implement the Fruit example using a set<Fruit*,
Fruit_comparison>. Discuss the differences between the two
implementations.

*/

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <chrono>
#include <set>

using namespace std::chrono;
using std::string;

struct Fruit {
    string name;
    int count;
    double unit_price;
    year_month_day last_sale_date;
};

struct Fruit_order {
    bool operator()(const Fruit& a, const Fruit& b) const
    {
        return a.name<b.name;
        }
};

struct Fruit_comparison {
    bool operator()(const Fruit* a, const Fruit* b) const {
        return ((*a).name < (*b).name);
    }

};

int main () {
    std::set<Fruit*, Fruit_comparison> inventory; // use Fruit_comparison(x,y) to compare Fruits
    //This method is more efficient, since it avoids direct copying, but set won't OWN the elements, so deletion is our responsibility
    return 0;
}