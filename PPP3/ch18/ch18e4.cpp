/*
Modify class Link from §15.7 to be a template with the type of
value as the template argument. Then redo exercise 13 from
Chapter 16 with Link<God>.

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

template <typename T>
class Link {
public:
    Link(T v, Link* s = nullptr, Link* p = nullptr): //Constructor
        value{v}, succ{s}, prev{p} {};

    T value;
    Link* next () const {return succ;}
    Link* prv () const {return prev;}

    Link* insert(Link* n); // insert n before this object
    Link* add(Link* n); // insert n after this object
    Link* erase(); // remove this object from list

    Link* find(const T& s); // find s in list

    Link* advance(int n) ; // move n positions in list
    Link* add_ordered(Link* n); //insert n in its lexographical position
    void print_all ();



private:
    Link* succ;
    Link* prev;
};

template <typename T>
Link<T>* Link<T>::insert(Link<T>* n) {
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

template <typename T>
Link<T>* Link<T>::add(Link<T>* n) {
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

template <typename T>
Link<T>* Link<T>::erase() {
    //Remove this object from list
    Link* p = this;
    if (prev) prev->succ = succ;
    if (succ) succ->prev = prev;

    Link* next_node = succ; // Save the next node before wiping!
    
    prev = nullptr; // Sever ties to the old list
    succ = nullptr;
    
    return next_node;
}

template <typename T>
Link<T>* Link<T>::find(const T& s) {
    Link* p = this;
    for( ; p != nullptr; p = p->next()) {
        if (p->value == s) return p;
    }
    return nullptr;
}

template <typename T>
Link<T>* Link<T>::advance(int n) {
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

 template <typename T>
 void Print (Link<T>* p) {
    for ( ; p != nullptr; p = p->next()){
        cout << p->value << ' ';
    }
    cout << '\n';
 }

 template <typename T>
 void Link<T>::print_all () {
    Link *p = this;
    for ( ; p != nullptr; p = p->next()){
        cout << p->value.name << ' ' << p->value.mythology << ' ' << p->value.vehicle << ' ' << p->value.weapon << '\n';
    }
    cout << '\n';
 }

 template <typename T>
 Link<T>* Link<T>::add_ordered(Link<T>* n) {

    //Need to go to the head of the list
    Link* p = this;

    if (n == nullptr) return p;
    if (p == nullptr) return n;

    for ( ; p && p->prev != nullptr; p = p->prev ) { }
    //Now p is at the head of the list, now we will move  forward  until n's name is greater than the others
    
    for ( ; p && p->succ != nullptr && n->value.name > p->value.name; p = p->succ  ) {}
    //Now p is either at end of list, or at position, which is just before
    //add n just before this
   
    if (p->value.name > n->value.name) p = p->insert(n);
    else p = p->add(n);
    for ( ; p && p->prev != nullptr; p = p->prev ) { }
    Link* head = p;
    return head;
    
}




int main () {
    Link<God>* all_gods = new Link(God{"Zeus", "Greek", "Chariot drawn by eagles", "Thunderbolt"});
    all_gods = all_gods->insert(new Link(God{"Odin", "Norse", "Eight-legged horse Sleipnir", "Spear Gungnir"}));
    all_gods = all_gods->insert(new Link(God{"Ra", "Egyptian", "Solar Barge", "Sun Disk"}));
    all_gods = all_gods->insert(new Link(God{"Athena", "Greek", "Chariot", "Spear and Aegis"}));
    all_gods = all_gods->insert(new Link(God{"Thor", "Norse", "Chariot drawn by goats", "Hammer Mjolnir"}));
    all_gods = all_gods->insert(new Link(God{"Anubis", "Egyptian", "None", "Flail"}));
    all_gods = all_gods->insert(new Link(God{"Ares", "Greek", "Chariot of fire horses", "Spear"}));
    all_gods = all_gods->insert(new Link(God{"Freja", "Norse", "Chariot drawn by cats", "Magic cloak"}));
    all_gods = all_gods->insert(new Link(God{"Horus", "Egyptian", "Solar Barge", "Spear"}));

    Link<God>* norse_gods = nullptr;
    Link<God>* greek_gods = nullptr;
    Link<God>* egyptian_gods = nullptr;
    
    Link<God>* p = all_gods;
    Link<God>* Next = p->next();
    for ( ; p!= nullptr; p = Next) {
        Next = p->next();
        if (p == all_gods) all_gods = p->next();
        if (p->value.mythology == "Norse") {
            p->erase();
            if (!norse_gods) norse_gods = p;
            else norse_gods = norse_gods->add_ordered(p);
        }
        else if (p->value.mythology == "Greek") {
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