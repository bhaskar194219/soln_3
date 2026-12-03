/*
Create a Patron class for the library. The class will have a user’s
name, library card number, and library fees (if owed). Have
functions that access this data, as well as a function to set the fee of
the user. Have a helper function that returns a Boolean (bool)
depending on whether or not the user owes a fee.

*/


#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <stdexcept>
#include <chrono>


using std::string;
using std::vector;
using std::cout;
using namespace std::chrono; //important

inline void error(const string& s) {
    throw std::runtime_error(s);
}

class Patron {
public:
    Patron(string n, int l, double f): name{n}, libcard_num{l}, fees_owed{f} {};
    const string &get_name() const {return name;}
    int get_libcardnum() const {return libcard_num;}
    double get_feesowed() const {return fees_owed;}
    bool is_owed () const;
    void set_fee (double fee) {
        fees_owed = fee;
    }

private:
    string name;
    int libcard_num;
    double fees_owed = 0;


};

bool Patron::is_owed() const {
    return (fees_owed) > 0;
}

class Book {


public:
    
    enum class genre {
    fiction, nonfiction, periodical, biography, children
    };


    bool isbn_check () const;
    Book(string t, string a, year_month_day cd, string i, genre g): title{t}, author{a}, copyright_date{cd}, isbn{i}, book_genre{g} 
    {
        if (!isbn_check()) error("Bad input\n");
    };
    const string& find_title() const {return title;}
    const string& find_author() const {return author;}
    const year_month_day& find_copyright_date() const {return copyright_date;}
    const string& find_isbn() const {return isbn;}
    genre get_genre() const {return book_genre;}

    void check_in();
    void check_out();


private:

    string title;
    string author;
    year_month_day copyright_date; //use like copyright_date = year{1995}/February(or 2)/22
    string isbn;
    genre book_genre;
    bool checked_out = false; //initialization

};

bool operator== (const Book& b1, const Book& b2) {
    return (b1.find_isbn() == b2.find_isbn());
    
}

bool operator!= (const Book& b1, const Book& b2) {
return (!(b1 == b2));
}

//for g, we need to specifically overload << operator
std::ostream& operator<< (std::ostream& os,const Book::genre& g) {
    int i = static_cast<int>(g);
    switch(i) {
        case 0: os << "fiction"; break;    case 1: os << "nonfiction"; break;
        case 2: os << "periodical"; break; case 3: os << "biography"; break;
        case 4: os << "children"; break;
        }
    return os;
}
std::ostream& operator<< (std::ostream& os, const Book& b) {
    //replace cout with os
    os << b.find_title() << '\n' << b.find_author() << '\n' << b.find_isbn() << '\n' << b.get_genre() << '\n' ;
    //NEED TO PRINT GENRE
    return os;
}


void Book::check_in()  {
    if (checked_out == false) {
        cout << "Already checked in\n";
        return;
    }
    cout << "Checked in\n";
    checked_out = false;
    return;
}

void Book::check_out() {
    if (checked_out == true) {
        cout << "Already checked out\n";
        return;
    }
    cout << "Checked out\n";
    checked_out = true;
    return;
}

bool Book::isbn_check() const {
    if (isbn.length() == 0) return false;
    int num = 0;
    if (!isdigit(isbn[0]) || !isalnum(isbn[isbn.length() - 1]) ) return false; //isalnum checks if it is alphanumeric
    for (int i = 0; i < isbn.length(); i++) {
    if (num > 3) return false;

    //check if its an integer, if so ignore, if not integer, it should be '-', and  for that it should be preceded and succeded by another integer, the hyphen
    //how do i check that it is the last lettter or not?

    
    if (!(isdigit(isbn[i])) && isbn[i] != '-' && i != isbn.length() - 1) return false;
    if (isbn[isbn.length() - 1] == '-') return false;

    if (isbn[i] == '-') num++;
    }
    if (num != 3) return false;
    return true;
}

int main () {
    return 0;
}
