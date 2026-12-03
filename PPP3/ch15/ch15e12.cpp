/*
Modify the Link class from §15.7 to 
hold a value of a struct God.
struct God should have members of type string: name, mythology,
vehicle, and weapon.
For example, God{"Zeus", "Greek", "",
"lightning"} and God{"Odin", "Norse", "Eight−legged flying horse called
Sleipner", "Spear called Gungnir"}.
Write a print_all() function that lists gods with their attributes one per line.
Add a member function add_ordered() that places its new element in its correct
lexicographical position. 
Using the Links with the values of type God, make a list of gods from three mythologies; 
then move the elements (gods) from that list to three lexicographically ordered
lists – one for each mythology.

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using std::cout;
using std::cin;
using std::string;
using std::vector;

struct God {
        God(string n, string m, string v, string w): name{n}, mythology{m}, vehicle{v}, weapon{w} {};
        string name, mythology, vehicle, weapon;
    };

class Link {
private:
    
    Link* succ;
    Link* prev;

public:
    Link(God g, Link* s = nullptr, Link* p = nullptr): //Constructor
         succ{s}, prev{p}, a_god{g} {};

    God a_god;
    Link* next () const {return succ;}
    Link* prv () const {return prev;}

    Link* insert(Link* n); // insert n before this object
    Link* add(Link* n); // insert n after this object
    Link* add_ordered(Link* n); //insert n in its lexographical position
    Link* erase(); // remove this object from list

    Link* find(const string& s); // find s in list

    Link* advance(int n) ; // move n positions in list
    void print_all ();

};

Link* Link::add_ordered(Link* n) {

    //Need to go to the head of the list
    Link* p = this;

    if (n == nullptr) return p;
    if (p == nullptr) return n;

    for ( ; p && p->prev != nullptr; p = p->prev ) { }
    //Now p is at the head of the list, now we will move  forward  until n's name is greater than the others
    
    for ( ; p && p->succ != nullptr && n->a_god.name > p->a_god.name; p = p->succ  ) {}
    //Now p is either at end of list, or at position, which is just before
    //add n just before this
   
    if (p->a_god.name > n->a_god.name) p = p->insert(n);
    else p = p->add(n);
    for ( ; p && p->prev != nullptr; p = p->prev ) { }
    Link* head = p;
    return head;
    
}

Link* Link::insert(Link* n) {
    //Insert n BEFORE this object
    Link* p = this; //since p is easier to type
    
    if (n == nullptr) return p;
    if (p == nullptr) return n;

    n->succ =  p;
    n->prev = p->prev;
    if (prev) {
        prev->succ = n;
    } 
    prev = n;
    return n;
}

Link* Link::add(Link* n) {
    //Add n AFTER this object
    Link* p = this;

    if (n == nullptr) return p; //Nothing to insert
    if (p == nullptr) return n; //Nothing to insert into

    n->prev = p;
    if (succ) { //if succ of p exists
        succ->prev = n; 
    }
    n->succ = p->succ;
    succ = n;
    return n;
}

Link* Link::erase() {
    //Remove this object from list
    Link* p = this;
    if (prev) prev->succ = succ;
    if (succ) succ->prev = prev;
    prev = nullptr;
    succ = nullptr;
    return succ;
}

Link* Link::find(const string& s) {
    Link* p = this;
    for( ; p != nullptr; p = p->next()) {
        if (p->a_god.name == s) return p;
    }
    return nullptr;
}

Link* Link::advance(int n) {
    Link* p = this;
    
    
    if ( n > 0) {
        for ( ; n > 0 && p; n-- ) {
            p = p -> succ;
        }
        
    }
    else if ( n < 0) {
        for ( ; n < 0 && p; n++) {
            p = p->prev;
        }
    }
    
    return p;
 }

 void Link::print_all () {
    Link *p = this;
    for ( ; p != nullptr; p = p->next()){
        cout << p->a_god.name << ' ' << p->a_god.mythology << ' ' << p->a_god.vehicle << ' ' << p->a_god.weapon << '\n';
    }
    cout << '\n';
 }


int main () {
    Link* all_gods = new Link(God{"Zeus", "Greek", "Chariot drawn by eagles", "Thunderbolt"});
    all_gods = all_gods->insert(new Link(God{"Odin", "Norse", "Eight-legged horse Sleipnir", "Spear Gungnir"}));
    all_gods = all_gods->insert(new Link(God{"Ra", "Egyptian", "Solar Barge", "Sun Disk"}));
    all_gods = all_gods->insert(new Link(God{"Athena", "Greek", "Chariot", "Spear and Aegis"}));
    all_gods = all_gods->insert(new Link(God{"Thor", "Norse", "Chariot drawn by goats", "Hammer Mjolnir"}));
    all_gods = all_gods->insert(new Link(God{"Anubis", "Egyptian", "None", "Flail"}));
    all_gods = all_gods->insert(new Link(God{"Ares", "Greek", "Chariot of fire horses", "Spear"}));
    all_gods = all_gods->insert(new Link(God{"Freja", "Norse", "Chariot drawn by cats", "Magic cloak"}));
    all_gods = all_gods->insert(new Link(God{"Horus", "Egyptian", "Solar Barge", "Spear"}));

    Link* norse_gods = nullptr;
    Link* greek_gods = nullptr;
    Link* egyptian_gods = nullptr;
    
    Link* p = all_gods;
    Link* Next = p->next();
    for ( ; p!= nullptr; p = Next) {
        Next = p->next();
        if (p == all_gods) all_gods = p->next();
        if (p->a_god.mythology == "Norse") {
            p->erase();
            if (!norse_gods) norse_gods = p;
            else norse_gods = norse_gods->add_ordered(p);
        }
        else if (p->a_god.mythology == "Greek") {
            p->erase();
            if (!greek_gods) greek_gods = p;
            else greek_gods = greek_gods->add_ordered(p);
        }
        else {
            p->erase();
            if (!egyptian_gods) egyptian_gods = p;
            else egyptian_gods = egyptian_gods->add_ordered(p);
        }
    }

    norse_gods->print_all();
    greek_gods->print_all();
    egyptian_gods->print_all();

    return 0;
 }