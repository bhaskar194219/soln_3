/*
Create a Library class. Include vectors of Books and Patrons. Include a
struct called Transaction to record when a book is checked out. Have
it include a Book, a Patron, and a Date. Make a vector of Transactions
to keep a record of which books are out. Create functions to add
books to the library, add patrons to the library, and check out books.
Whenever a user checks out a book, have the library make sure that
both the user and the book are in the library. If they aren’t, report an
error. Then check to make sure that the user owes no fees. If the
user does, report an error. If not, create a Transaction, and place it in
the vector of Transactions. Also write a function that will return a
vector that contains the names of all Patrons who owe fees.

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
    bool is_checkedout () const {return checked_out;}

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

class Library {
private: 
    vector<Book> books;
    vector<Patron> patrons;
    struct Transaction { //Records when a book is checked out
        Book b;
        Patron p;
        year_month_day d;
    };
    vector <Transaction> books_out;
public: 
    void add_book(const string &Title,const string& Author, year_month_day CopyrightDate, const string& ISBN, Book::genre gen);
    void add_patron(const string& name, int libc_num, double FeeOwed);
    void checkout_book(Book& b, Patron p, year_month_day date); //on checking out, lib should check user & book are in  lib, else error. Check no fees owed, else error
    //if nothing owed, and user & book in lib, make transaction & push it in vector
    vector<string> feeowed_patrons (); //returns vector containing names of fee owed patrons
};

void Library::add_book(const string &Title,const string& Author, year_month_day CopyrightDate, const string& ISBN, Book::genre gen)
{
    //first we need to check if the book is already there, we will compare using isbn, since that is unique to each book
    for(const Book& b: books) {
        if (b.find_isbn() == ISBN) error("Book already exists\n");
    }
    books.push_back({Title, Author, CopyrightDate, ISBN, gen});
}

void Library::add_patron(const string& name, int libc_num, double FeeOwed) {
    //check if patron already exists, compare libc numbers
    for(const Patron& p: patrons) {
        if (p.get_libcardnum() == libc_num) error("Patron already exists\n");
    }
    patrons.push_back({name, libc_num, FeeOwed});
}

void Library::checkout_book(Book& b, Patron p, year_month_day date) {
    //First check if book is checked is there in vector or not, then see if it has already been checked out
    //check book using isbn, patron using libc_num
    
    bool book_found = false, pat_found = false;
    for (Book& b1: books) {
        if (b1.find_isbn() == b.find_isbn()) {
            if (b1.is_checkedout()) error("Book already checked out\n");
            book_found = true; break;}
    }
    for (const Patron& p1: patrons) {
        if (p1.get_libcardnum() == p.get_libcardnum()) {pat_found = true; break;}
    }
    if (!book_found) error("Book not found\n");
    if (!pat_found) error("Patron not found\n");
    if (p.get_feesowed() != 0) error("Fees owed\n");
    books_out.push_back({b, p, date});
    
    for (Book& b1: books) {
        if (b1.find_isbn() == b.find_isbn()) {
        b1.check_out();
        break;}
    }
    
}

vector<string> Library::feeowed_patrons() {
    vector<string>list;
    for (const Patron& p: patrons) {
        if (p.is_owed()) list.push_back(p.get_name());
    }
    return list;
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

int main () 
try {
    /*
    /---------------------------------------------------------------------------------------------------------------------------------------------
    NOTE:- This is sample ai generated main() to test the code.
    /----------------------------------------------------------------------------------------------------------------------------------------------
    */
    Library my_lib;

    // 1. Add some books to the library
    cout << "--- Adding Books ---\n";
    my_lib.add_book("Dune", "Frank Herbert", year{1965}/August/1, "0-441-17271-7", Book::genre::fiction);
    my_lib.add_book("A Brief History of Time", "Stephen Hawking", year{1988}/March/1, "0-553-10953-7", Book::genre::nonfiction);
    cout << "Books added successfully!\n\n";

    // 2. Add some patrons
    cout << "--- Adding Patrons ---\n";
    my_lib.add_patron("Alice", 1001, 0.0);
    my_lib.add_patron("Bob", 1002, 5.50); // Bob owes money!
    cout << "Patrons added successfully!\n\n";

    // 3. Let's see who owes money
    cout << "--- Fee Report ---\n";
    vector<string> debtors = my_lib.feeowed_patrons();
    for (const string& name : debtors) {
        cout << name << " owes fees to the library.\n";
    }
    cout << "\n";

    // 4. Let's try a successful checkout
    cout << "--- Checkout Test ---\n";
    Book dummy_book("Dune", "Frank Herbert", year{1965}/August/1, "0-441-17271-7", Book::genre::fiction);
    Patron dummy_patron("Alice", 1001, 0.0);
    
    my_lib.checkout_book(dummy_book, dummy_patron, year{2024}/August/1);
    cout << "Alice successfully checked out Dune!\n\n";

    // 5. Let's trigger an error intentionally (Bob tries to check out a book but owes fees)
    cout << "--- Error Test ---\n";
    Patron bob_dummy("Bob", 1002, 5.50);
    Book dummy_book2("A Brief History of Time", "Stephen Hawking", year{1988}/March/1, "0-553-10953-7", Book::genre::nonfiction);
    
    cout << "Attempting to let Bob check out a book...\n";
    my_lib.checkout_book(dummy_book2, bob_dummy, year{2024}/August/1); // This will throw an error!
    
    return 0;
} 
catch (std::runtime_error& e) {
    std::cerr << "Library Error caught: " << e.what() << '\n';
    return 1;
}
catch (...) {
    std::cerr << "Unknown error!\n";
    return 2;
}