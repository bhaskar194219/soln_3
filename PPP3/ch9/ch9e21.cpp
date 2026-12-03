/*
Define a Roman_int class for holding Roman numerals (as ints) with
a << and >>. Provide Roman_int with an as_int() member that returns
the int value, so that if r is a Roman_int, we can write cout << "Roman"
<< r << " equals " << r.as_int() << ’\n’;.

*/


#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}


string return_romstr(int n) {
    /*
    To convert an integer to a Roman numeral, you use a subtractive greedy algorithm. You match the highest possible value from a lookup 
    table, subtract it, and repeat until the number reaches zero.
    */
   
    string val;
    
    if (n > 3999 || n <= 0) error("Cannot yet represent as Roman int");
    val = ""; //first clear the int, then we will concatenate it.

    for ( ; n > 0; ) {
        if (n >= 1000) {
            n -= 1000; 
            val += "M";
        }

        else if (n >= 900)  {
             n -= 900; 
             val += "CM"; } // Subtractive 900

        else if (n >= 500) {
            n -= 500;
            val += "D";
        }

        else if (n >= 400)  {
            n -= 400;  
            val += "CD"; } // Subtractive 400

        else if (n >= 100) {
            n -=100;
            val += "C";
        }

        else if (n >= 90)   {
            n -= 90;   
            val += "XC"; } // Subtractive 90

        else if (n >= 50) {
            n -= 50;
            val += "L";
        }

        else if (n >= 40)   { 
            n -= 40;   
            val += "XL"; } // Subtractive 40

        else if (n >= 10) {
            n -= 10;
            val += "X";
        }

        else if (n >= 9)    { 
            n -= 9;    
            val += "IX"; } // Subtractive 9

        else if (n >= 5) {
            n -= 5;
            val += "V";
        }

        else if (n >= 4)    { 
            n -= 4;    
            val += "IV"; } // Subtractive 4
            
        else if (n >= 1) {
            n -= 1;
            val += "I";
        }

    }
    return val;
}


int romletterto_int (char ch) {
    ch = toupper(ch);
    if (ch == 'I') return 1;
    if (ch == 'V') return 5;
    if (ch == 'X') return 10;
    if (ch == 'L') return 50;
    if (ch == 'C') return 100;
    if (ch == 'D') return 500;
    if (ch == 'M') return 1000;
    return 0; //Ignore invalid characters
}

int roman_to_int(const string& val) {
    int sum = 0;
    for (int i = 0; i < val.size(); i++) {
        if (i + 1 < val.size()) {
                int cur = romletterto_int(val[i]), next = romletterto_int(val[i+1]);
                if (cur >= next) sum += cur;
                if (cur < next) sum -= cur;
        }
        if (i + 1 == val.size()) sum += romletterto_int(val[i]);
    }
    return sum;
}



class Roman_int {
private:
string val = "";

public:

Roman_int(int n); //constructor
string get_roman () const {return val;}
int as_int() const;
void set_value (int n);

};

bool check_rom (const string& s) {
    string s1 = s;
    for (char& ch: s1) {
        ch =  toupper(ch);
        if (ch != 'I' && ch != 'V' && ch != 'X' && ch != 'L' && ch != 'C' && ch != 'D' && ch != 'M') return false;
    }
    int value = roman_to_int(s);
    string roman_str = return_romstr(value);
    return s1 == roman_str;
}



std::ostream& operator<< (std::ostream& os, const Roman_int& a) {
    os << a.get_roman();
    return os;
}

std::istream& operator>> (std::istream& is, Roman_int& a) {
    string s;
    is >> s;
    if (!check_rom(s)) error("Bad input");
    a.set_value(roman_to_int(s));
    return is;
}



Roman_int::Roman_int(int n) {
    set_value(n);
}


/*
I = 1
V = 5
X = 10
L = 50
C = 100
D = 500
M = 1,000 //I won't be able to easily type larger than this with this keyboard

Iterate through the string from left to right.
Look at the current character value and the next character value.
If the current value is greater than or equal to the next value, add it 
to the total running sum.
If the current value is less than the next value, subtract it from the total running sum.
Process the final character by adding its value to the total.
*/

int Roman_int::as_int() const {
    return roman_to_int(val);
}


void Roman_int::set_value(int n) {
    if (n > 3999 || n <= 0) error("Cannot yet represent as Roman int");
    val = return_romstr(n);
}

