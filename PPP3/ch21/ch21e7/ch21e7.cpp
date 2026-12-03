/*
Define an Order class with (customer) name, address, data, and
vector<Purchase> members. 

Purchase is a class with a (product) name, unit_price, and count members. 
Define a mechanism for reading and writing Orders to and from a file. 
Define a mechanism for printing Orders. 

Create a file of at least ten Orders, read it into a vector<Order>,
sort it by name (of customer), and write it back out to a file. 

Create another file of at least ten Orders of which about a third are the same
as in the first file, read it into a list<Order>, sort it by address (of
customer), and write it back out to a file. Merge the two files into a
third using std::merge().

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <concepts>
#include <algorithm>
#include <iterator>
#include <list>
#include <fstream>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}


class Purchase {
public:
    string prod_name;
    double unit_price;
    int count_members;


};

class Order {
private:
    
public:
    string c_name;
    string address;
    string date;
    int num_purchases;
    vector<Purchase> members;
    
    //which type for data?

};


std::ostream& operator<< (std::ostream& os, Order o) {
    os << o.c_name << '\n' << o.address << '\n' << o.date << '\n' << o.num_purchases  <<  "\n";
    for (const Purchase& p: o.members) {
        os << p.prod_name << ' ' << p.unit_price << ' ' << p.count_members << '\n';
    }
    os << "\n";
    return os;
}

std::istream& operator>> (std::istream& is, Order& o) {
    std::getline(is, o.c_name);
    if (!is) return is;
    std::getline(is, o.address);
    is >> o.date >> o.num_purchases;
    Purchase p;
    for (int num_purch = 0; num_purch < o.num_purchases ; num_purch++ ) {
        is >> p.prod_name >> p.unit_price >> p.count_members;
        o.members.push_back(p);
    }
    is.clear();
    string dummy;
    std::getline(is, dummy); // Eats the newline after the last count_members
    std::getline(is, dummy); // Eats the blank line separating the orders
    return is;
}

bool order_cmp (const Order& o1,const Order& o2) {
    return o1.c_name < o2.c_name;
}


bool addr_cmp (const Order& o1,const Order& o2) {
    return o1.address < o2.address;
}

int main () {
    vector<Order> v;
    std::ifstream ifs {"ch21e7text.txt"};
    if (!ifs) error("Cannot open input file");
    
    for (Order o; ifs >> o; ) {
        v.push_back(o);
        o.members.clear();
    }

    std::sort(v.begin(), v.end(), order_cmp);

    std::ofstream ofs {"ch21e7o.txt"};
    if (!ofs) error("Cannot open output file");

    for (const Order& o3: v) {
        ofs << o3 << '\n';
    }

    std::list<Order> lst;
    std::ifstream lfs {"ch21e7text2.txt"};
    if (!lfs) error("Cannot open 2nd input file");

    for (Order o; lfs >> o; ) {
        lst.push_back(o);
        o.members.clear();
    }

    lst.sort(addr_cmp);

    std::ofstream ofs2 {"ch21e7o2.txt"};
    if (!ofs2) error("Cannot open 2nd output file");

    for (const Order& o3: lst) {
        ofs2 << o3 << '\n';
    }

    //To merge, both should be sorted by same criteria
    lst.sort(order_cmp);

    std::ofstream ofs3 {"ch21e7_merged.txt"};
    if (!ofs3) error("Cannot open 3rd output file");

    std::merge(v.begin(), v.end(), lst.begin(), lst.end(), std::ostream_iterator<Order>(ofs3, "\n"), order_cmp );

    return 0;
}