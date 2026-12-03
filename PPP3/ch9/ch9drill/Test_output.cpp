/*
[1] Start a program called Test_output.cpp. Declare an integer birth_year
and assign it the year you were born.
[2] Output your birth_year in decimal, hexadecimal, and octal form.
[3] Label each value with the name of the base used.
[4] Did you line up your output in columns using the tab character? If
not, do it.
[5] Now output your age.
[6] Was there a problem? What happened? Fix your output to decimal.
[7] Go back to 2 and cause your output to show the base for each
output.
[8] Try reading as octal, hexadecimal, etc.:

cin >> a >>oct >> b >> hex >> c >> d;
cout << a << '\t'<< b << '\t'<< c << '\t'<< d << '\n';
Run this code with the input
1234 1234 1234 1234
Explain the results.

[9] Write some code to print the number 1234567.89 three times, first
using defaultfloat, then fixed, then scientific forms. Which output form
presents the user with the most accurate representation? Explain
why.

[10] Make a simple table including last name, first name, telephone
number, and email address for yourself and at least five of your
friends. Use strings to hold all values, even for the phone numbers.
Experiment with different field widths until you are satisfied that
the table is well presented.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <ios>
#include <format>
#include <chrono>
#include <cctype>
#include <iomanip>

using std::cout;
using std::vector;
using std::string;
using std::runtime_error;
using std::cin;
using std::dec;
using std::hex;
using std::oct;

inline void error (const string& s) {
    throw runtime_error(s);
}

constexpr int max_name_len = 20;
constexpr int tel_len = 10;
constexpr int max_email_len = 35;
constexpr char terminating_char = '7';
constexpr int min_len = 6;

struct ind_details {
    string fname;
    string lname;
    string telephone;
    string email;
};

std::istream& operator>> (std::istream& is, ind_details& id) {
    is >> id.fname ;
    if (!is) return is;
    if (id.fname.at(0) ==  terminating_char) return is;
    is >> id.lname >> id.telephone >> id.email;
    return is;
}

std::ostream& operator<< (std::ostream& os, const ind_details& id) {
    os << std::setw(max_name_len) << id.fname << '\t' << std::setw(max_name_len) << id.lname << '\t' 
    << std::setw(tel_len)<< id.telephone << '\t' << std::setw(max_email_len) << id.email << '\n';
    return os;
}

bool is_valid (const ind_details& ind);

void read_store (vector<ind_details>& details);

int main () 
try {
int birth_year = 2006;
/*
//addinng std::showbase causes 0 to prefix octals ans 0x to prefix hexadecimals
cout << std::showbase << "Decimal: " << std::dec << birth_year << '\t' << "Hexadecimal: " << std::hex << birth_year << '\t' << "Octal: " << std::oct << birth_year << '\n'
     << "Age: " << std::dec << 2026 - birth_year << '\n'; */
/*
cout << "Enter 4 integers, in dec, octal, hex and hex respectively\n";
int a = 0, b = 0, c = 0, d = 0;
cin >> a >>oct >> b >> hex >> c >> d; //a is dec, b is oct, c and d are hex
cout << a << '\t'<< b << '\t'<< c << '\t'<< d << '\n';
//a is read a decimal value, b is read as an octtal value and 01234 is equal to 668 in decimal, 0x1234 in equal to 4660 in decimal. ouput is by default iin decimal
*/

/*
double d = 1234567.89;
cout << std::defaultfloat << d << '\t'
     << std::fixed << d << '\t'
     << std::scientific << d 
     << '\n'

     //fixed asumes precision of 6 digits, but it prints all the original values, scientific is next most accurate
;*/

/*
[10] Make a simple table including last name, first name, telephone
number, and email address for yourself and at least five of your
friends. Use strings to hold all values, even for the phone numbers.
Experiment with different field widths until you are satisfied that
the table is well presented.

*/


//min field width is while printing, so we will take 20 for 1st name, 20 for last name, 10 for telephone (fixed), and 35 for email.

vector <ind_details> details; //vector of atleast size 6 (me + 4 friends)

read_store(details);
cout << '\n' << std::setw(max_name_len) << "First Name" << '\t' << std::setw(max_name_len) << "Last Name" << '\t' <<
     std::setw(tel_len) << "Telephone" << '\t' << std::setw(max_email_len) << "Email" << '\n';
cout << "\nYour details: \n" << details.at(0) << '\n' << "\nDetails of friends: \n";
for (int i = 1; i < details.size(); i++) { 
    cout << details.at(i);
}


return 0;

}
catch (runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}
catch(std::out_of_range& e) {
    std::cerr << "Out of range\n";
    return -2;
}

catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -3;
}



void read_store (vector<ind_details>& details) {
    
ind_details my_det;
//Need overload operator for ind_details

cin.exceptions(cin.exceptions() | std::ios::badbit); //throw exception if bad();

cout << "\nEnter your details: first name, last name, telephone number, and email id\n";
bool valid_input = false;
do {
cin >> my_det;
if (!cin) break;
valid_input = is_valid(my_det);
if (my_det.fname.at(0) == terminating_char) {
    cout << "Can't terminate now\n";
    continue;
}

if (!valid_input) {cout << "Bad input, retry\n";
    cin.clear();
    string dummy;
    std::getline(cin, dummy); //to clear buffer
    }
} while (!valid_input);

if ((!cin && cin.eof()) || (!cin && cin.fail())) error("Bad input\n");

details.push_back(my_det);

//now for 5 more people atleast

for (;;) {
    ind_details other_det;
    cout << "\nEnter details (of friend): first name, last name, telephone number, and email id\n";
    
    bool valid = false, stop = false;
    do {
    cin >> other_det;
    if (!cin) break;
    valid = is_valid(other_det);
    if (!valid) {
        if (other_det.fname[0] == terminating_char && details.size() >= min_len) {
            stop = true; //to help get out of nested loop
            break;
        }
        else if (other_det.fname.at(0) == terminating_char) {cout << "Can't terminate now\n"; continue; }
        cout << "Error, try again\n";
        cin.clear();
        string dummy;
        std::getline(cin, dummy); //to clear buffer
    }
    }
    while (cin && !valid); //ie it'll stop if properly read & valid, if not properly read, deal with it
    //if is_valid is false, and 1st char 7, break;

    if (stop) break;

    //need to see if cin suceded
    if (!cin) {
        if (cin.eof()) { //if end of file, check if 5 done, if so return
            if (details.size() >= min_len) break;
            cin.clear();
            
            //To clear buffer, use dummy getline to throw it away

            //Cannot recover, abort
            error("End of file reached before sufficient input was obtained\n");
        }
        if (cin.fail()) error("Bad input\n"); //Since ALL of them are strings, fail() is rare, so if it happens, don't try to recover
        //for bad(), it will automatically throw error    
        
        //we will keep terminating char as 7, for name, and size of details should be atleast six
    }
    //will keep reading until valid input
    

    details.push_back(other_det);

}
}


bool is_valid (const ind_details& ind) {
    if(ind.fname.empty()) return false;
    if (ind.fname.at(0) == terminating_char) return false; //first check for terminating char

    if (ind.fname.size() > max_name_len || ind.lname.size() > max_name_len || ind.telephone.size() != tel_len || 
        ind.email.size() > max_email_len )
             return false;

    //while reading, we will make sure to read only 1 word for name etc, and for email, so no need to check that
    //Need to see that tele contains all digits, and email contains an '@', and some letters then, then a ".com"

    for(const char& ch: ind.fname) {
        if (!isalpha(ch)) return false;
    }

    for(const char& ch: ind.lname) {
        if (!isalpha(ch)) return false;
    }

    for (const char& ch: ind.telephone) {
        if (!isdigit(ch)) return false;
    }

    //Validating email
    int i = 0;
    bool atr_found = false, dot_found = false;

    for( ; i < ind.email.size(); i++) {
        //read until @ is found, then read until . is found, then read string com.
        if (ind.email[i] == '@' && i != 0) {
            atr_found = true;
            break;
        }
    }

    if (!atr_found) return false;
    int i_copy = ++i; //i has stopped at s[i] = '@', so we did ++i

    for ( ; i < ind.email.size(); i++) {
        if (ind.email[i] == '.' && i != i_copy) {
            dot_found = true;
            break;
        }
    }
    
    if (!dot_found) return false;
    int size = ind.email.size();
    
    i++;
    if (i == size) return false;
    
    char ch1, ch2, ch3;

    ch1 = ind.email.at(i++);
        if (i == size) return false;

    ch2 = ind.email.at(i++);
        if (i == size) return false;

    ch3 = ind.email.at(i++);
    string s = {ch1, ch2, ch3};
    if ((s != "com" && s != "org")  || i != size) return false;
    
    return true;
}
