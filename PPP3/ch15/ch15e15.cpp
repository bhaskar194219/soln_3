/*
Look up (e.g., on the Web) skip list and implement that kind of list.
This is not an easy exercise.

*/

/*
Skiplist are normal lists, but having more than 1 "levels", that is, at level 0 there is the normal singly joined list
at level 1, there is another singly joined list but it joins every 2nd element, 
level 2 joins every 4th element and so on

At the end of each list is null ptr, ie if there is no 4th element after a member, so nullptr
*/


//Not able to solve this:(
/*
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <random>

using std::string;
using std::vector;
using std::cout;
using std::cin;


inline void error (const string& s) {
    throw std::runtime_error(s);
}

struct skipnode {
    double value;
    vector<skipnode*> next;

    skipnode(int v, int level): value{v}, next{level + 1, nullptr} {}; //Constructor
};

class skiplist {
public:
    skiplist(int maxlevel, double prob): max_level{maxlevel},probability{prob} {};  //constructor
    ~skiplist() {delete this;} //destructor

    void insert(int value);
    bool find(int value);
    void erase(int value);
    void print();

private:
    int max_level = 0;     // Maximum levels allowed (e.g., 3)
    double probability = 0.5; // The coin-flip chance for growing taller (usually 0.5)
    int current_level = 0; // The current tallest node in the list
    skipnode* head = nullptr;    // The dummy head node
    int random_lvl ();
};

int skiplist::random_lvl() {
std::random_device rd;
    std::default_random_engine engine(rd());
    std::bernoulli_distribution distr(probability);

    int random_level = 0;
    for ( ;distr(engine) && random_level < max_level; random_level++ ) {};
    return random_level;
}

void skiplist::insert(int value) {
    int node_level = random_lvl();

    skipnode* new_node = new skipnode(value, node_level);
//Now skipnode has an array of node_level+1 , which are nexts
new_node->next[0] = 
}
*/