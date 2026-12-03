/*
Make a version of the calculator from Chapter 6 that accepts Roman
numerals rather than the usual Arabic ones, for example, XXI +
CIV == CXXV

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept> //For throwing runtime error
#include <cmath> //for fmod
#include <cctype> //and not ctype, for isalpha, isdigit

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const std::string &s) {

    throw std::runtime_error(s);

}


string return_romstr(int n) {
   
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


int Roman_int::as_int() const {
    return roman_to_int(val);
}


void Roman_int::set_value(int n) {
    if (n > 3999 || n <= 0) error("Cannot yet represent as Roman int");
    val = return_romstr(n);
}




double poww (double x, int i) { //cannot use pow, since that name is used for its token
	//basically raise x to the power i
	double result = 1;

	int k = abs(i);
	for (int j = 1; j <= k; j++) { //if power 0, this loop will not start, and result will be -1, automatically for i >= 1
		result *= x;
	}

	if (i < 0) {
        if (x == 0) error("Cannot divide by zero"); // e.g., pow(0, -2)
        return 1.0 / result;
    }

	return result;
}

struct Token {
	char kind;
	double value;
	std::string name;
	Token(char ch): kind{ch}, value{0} { } //fatal mistake, it should be kind {ch}, not kind (ch)
	Token(char ch, double val) :kind{ch}, value{val} { }
    Token(char ch, std::string name1): kind{ch}, name{name1} {}
};

class Token_stream {

public:
	Token_stream() :full{0}, buffer{0} { }

	Token get();
	void unget(Token t) 
        { buffer = t; full = true; }
	void ignore(char); //its function is to assist clean_up_mess, since it won't throw exception while looking for next semicolon

private:
    bool full; //is the buffer already full?
	Token buffer;


};

const char let = 'L';
const char quit = 'Q';
const char print = ';';
const char number = '8';
const char name = 'a';
const char sqrt1 = 's';
const char pow1 = 'p';

Token Token_stream::get()
{
	if (full) { full = false; return buffer; }
	char ch;
    
    //If we read string, that will be a problem if you don't leave gaps in input, also problem with brackets
    //so we will read char by char, if we find its I, V, X, L, C, D, M, then continue reading until we encounter something else
    //if so, unget that, and while checking, concatenate that to a string, then check it and return its int value
    
    //BUT that will conflict when we try to declare variables, so we will do it in default, no need to check for specific letters,
    //just use check_rom()

	std::cin >> ch;
	switch (ch) {
	case '(':
	case ')':
	case '+':
	case '-':
	case '*':
	case '/':
	case '%':
	case ';':
	case '=':
	case ',': //added so that we can use it for calling poww function 
		return Token(ch);  //let operators represent themselves
	case '.':
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
	{ 
        error ("Only roman numbers are acceptable\n");

	}
	case '#': return Token(let);
	default:
		if (isalpha(ch)) {
			std::string s; //starting with isalpha first makes sure that the name starts with a letter only
			s += ch;
			while (std::cin.get(ch) && (isalpha(ch) || isdigit(ch))) 
                s += ch;
			std::cin.unget(); //putback the last read ch into the input stream
			
			if (s == "exit") return Token(quit);
			if (s == "sqrt") return Token(sqrt1); //for sroot function
			if (s == "pow" ) return Token(pow1);

            if (check_rom(s)) {
                double val = roman_to_int(s);
                return Token(number, val);
            }

			return Token(name, s); //name is 'a', ie a char, and s is string
		}
		error("Bad token");
        return Token('0'); //to stop compiler warning
	}
}


/*
sqrt function is sqrt(expression), mandatory brackets, and high precedence
*/

void Token_stream::ignore(char c)
{
	if (full && c == buffer.kind) { //c can be any token, eg list, name etc
		full = false;
		return;
	}
	full = false;

	char ch;
	while (std::cin >> ch)
		if (ch == c) return; //skip ahead until c is found, we will use this for clean_up_mess for c = ;
}

class Variable {
public:
    std::string name;
	double value;
	Variable(std::string n, double v) :name{n}, value{v} { } //constructor for variable
};

std::vector<Variable> names;

double get_value(std::string s)
{
	for (int i = 0; i < names.size(); ++i)
		if (names[i].name == s) return names[i].value;
	error("get: undefined name " + s); //+ is used to join both strings
    return -3;
}

void set_value(std::string s, double d)
{
	for (int i = 0; i < names.size(); ++i)
		if (names[i].name == s) {
			names[i].value = d;
			return;
		}
	error("set: undefined name " + s); 
}

bool is_declared(std::string s)
{
	for (int i = 0; i < names.size(); ++i)
		if (names[i].name == s) return true;
	return false;
}

void define_name (const std::string &s, double n) {
	names.push_back(Variable(s, n));
}

Token_stream ts;

double expression(); //declaring prototype of expression first so that primary can call it



double primary() //deals with high precedence operators, like unary +, -, sqrt, and pow
{
	Token t = ts.get();
	switch (t.kind) {
	case '(':
	{	double d = expression();
	t = ts.get();
	if (t.kind != ')') error("')' expected");
    return d;
	}
	case '-':  //unary minus, to handle negative numbers
		return -primary();
	case '+': 	//unary plus
		return primary();

/*
statement will call expression, which calls term, which calls primary, then our sqrt is executed

*/

	case sqrt1: //now check for (, then expression, then )
	{
		t = ts.get();
		if (t.kind != '(') error("'(' expected");
		double d = expression();
		if (d < 0) error("sqrt is not defined for negative numbers");
		d = std::sqrt(d);
		t = ts.get();
		if (t.kind != ')') error("')' expected");	
		return d;		
	}
	
	case pow1: 
	{
		t = ts.get();
		if (t.kind != '(') error("'(' expected");
		double z = expression(); //for x
		t = ts.get();
		if (t.kind != ',') error ("',' expected");
		double r = expression();
		int r1 = static_cast<int>(r); //for i, explicitly casting
		if (r1 != r) error("pow() requires an integer for the exponent"); //since we require integer input
		double d = poww(z, r1);
		t = ts.get();
		if (t.kind != ')') error("')' expected");	

		return d;



	}

	case number:
		return t.value;
	case name:
		return get_value(t.name);
	default:
		error("primary expected");
        return 0; //to remove warning
	}
}

double term() //handles *, /, and %
{
	double left = primary();
	while (true) {
		Token t = ts.get();
		switch (t.kind) {
		case '*':
			left *= primary();
			break;
		case '/':
		{	double d = primary();
		if (d == 0) error("divide by zero");
		left /= d;
		break;
		}
        case '%': {
            double d = primary();
            if (d == 0) error("Cannot divide by zero");
            left = fmod(left, d); //fmod is a function from cmath, for modulo operations on double type 
            break;
        }

		default:
			ts.unget(t);
			return left;
		}
	}
}

double expression()
{
	double left = term();
	while (true) {  //keep checking for + - just after term until none are left
		Token t = ts.get();
		switch (t.kind) {
		case '+':
			left += term();
			break;
		case '-':
			left -= term();
			break;
		default:
			ts.unget(t);
			return left;
		}
	}
}

double declaration() //used after we detect token for "let"
{
	Token t = ts.get();
	if (t.kind != 'a') error("name expected in declaration");
	std::string name = t.name;
	if (is_declared(name)) error(name + " declared twice");
	Token t2 = ts.get();
	if (t2.kind != '=') error("= missing in declaration of " + name);
	double d = expression();
	names.push_back(Variable(name, d));
	return d;
}

double statement() //first check if "let" token is found, if so check for declaration, else just return expression
{
	Token t = ts.get();
	switch (t.kind) {
	case let:
		return declaration();
	
	default:
		ts.unget(t);
		return expression();
	}
}

void clean_up_mess()  //after error in calculate(), we don't want program to terminate
{
	ts.ignore(print);
}

//use const to make code more readable
const std::string prompt = "> "; 
const std::string result = "== ";

void calculate()
{
	while (true) try {
		std::cout << prompt;
		Token t = ts.get();
		while (t.kind == print) t = ts.get();
		if (t.kind == quit) return;
		ts.unget(t);
		std::cout << result << return_romstr(statement()) << '\n';
        
	}
	catch (std::runtime_error& e) {
		std::cerr << e.what() << '\n';
		clean_up_mess();
	}
}

int main()

try {
    //We we only mess with get(), which will handle the converting of roman to int
	calculate();
	return 0;
}
catch (std::runtime_error& e) {
	std::cerr << "exception: " << e.what() << '\n';
	char c;
	while (std::cin >> c && c != ';');
	return 1;
}
catch (...) {
	std::cerr << "exception\n";
	char c;
	while (std::cin >> c && c != ';');
	return 2;
}