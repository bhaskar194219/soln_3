/*
This exercise and the next few require you to design and implement
a Book class, such as you can imagine as part of software for a
library. Class Book should have members for the ISBN, title, author,
and copyright date. Also store data on whether or not the book is
checked out. Create functions for returning those data values.
Create functions for checking a book in and out. Do simple
validation of data entered into a Book; for example, accept ISBNs
only of the form n−n−n−x where n is an integer and x is a digit or a
letter. Store an ISBN as a string.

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

class Book {
public:
    bool isbn_check () const;
    Book(string t, string a, year_month_day cd, string i): title{t}, author{a}, copyright_date{cd}, isbn{i} 
    {
        if (!isbn_check()) error("Bad input\n");
    };
    string find_title() const {return title;}
    string find_author() const {return author;}
    year_month_day find_copyright_date() const {return copyright_date;}
    string find_isbn() const {return isbn;}

    void check_in();
    void check_out();

private:
    string title;
    string author;
    year_month_day copyright_date; //use like copyright_date = year{1995}/February(or 2)/22
    string isbn;
    bool checked_out = false; //initialization
};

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