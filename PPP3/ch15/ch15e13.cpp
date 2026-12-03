/*
Modify the “list of gods” example from §15.7 not to leak memory

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Link {
public:
    Link(string v, Link* s = nullptr, Link* p = nullptr): //Constructor
        value{v}, succ{s}, prev{p} {};

    string value;
    Link* next () const {return succ;}
    Link* prv () const {return prev;}

    Link* insert(Link* n); // insert n before this object
    Link* add(Link* n); // insert n after this object
    Link* erase(); // remove this object from list

    Link* find(const string& s); // find s in list

    Link* advance(int n) ; // move n positions in list

private:
    Link* succ;
    Link* prev;
};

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
    
    return succ;
}

Link* Link::find(const string& s) {
    Link* p = this;
    for( ; p != nullptr; p = p->next()) {
        if (p->value == s) return p;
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

 void Print (Link* p) {
    for ( ; p != nullptr; p = p->next()){
        cout << p->value << ' ';
    }
    cout << '\n';
 }

int main () 
try {

    Link* norse_gods =  new Link("Thor");
    norse_gods = norse_gods->insert(new Link("Odin"));
    norse_gods = norse_gods->insert(new Link("Zeus"));
    norse_gods = norse_gods->insert(new Link("Freja"));

    Link* greek_gods = new Link("Hera");
    greek_gods = greek_gods->insert(new Link("Athena"));
    greek_gods = greek_gods->insert(new Link("Mars"));
    greek_gods = greek_gods->insert(new Link("Poseidon"));

    //Zeus is a Greek god, rather than a Norse god, and the Greek god of war is Ares, not Mars

    Link* p = greek_gods->find("Mars");
    if (p) p->value = "Ares";

    Link* p1 = norse_gods->find("Zeus");
    if (p1) {
    if (p1 == norse_gods) norse_gods = p1->next();
    p1->erase();
    greek_gods = greek_gods->insert(p1);}

    Print(norse_gods);
    Print(greek_gods);
    
    for( ; norse_gods; ){ //cleaning up
        Link* next = norse_gods->next(); 
        delete norse_gods;
        norse_gods = next;
    }

    for ( ; greek_gods; ) {
        Link* next = greek_gods->next();
        delete greek_gods;
        greek_gods = next;
    }

    return 0;
}


catch (std::runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}