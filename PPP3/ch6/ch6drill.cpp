/*
[1] Starting from the file calculator08buggy.cpp, get the calculator to
compile.
[2] Go through the entire program and add appropriate comments.
[3] As you commented, you found errors (deviously inserted especially
for you to find). Fix them; they are not in the text of the book.
[4] Testing: prepare a set of inputs and use them to test the calculator. Is
your list pretty complete? What should you look for? Include
negative values, 0, very small, very large, and “silly” inputs.
[5] Do the testing and fix any bugs that you missed when you
commented.
[6] Add a predefined name k meaning 1000.
[7] Give the user a square root function sqrt(), for example, sqrt(2+6.7).
Naturally, the value of sqrt(x) is the square root of x; for example,
sqrt(9) is 3. Use the standard-library sqrt() function to implement that
calculator sqrt(). Remember to update the comments, including the
grammar.
[8] Catch attempts to take the square root of a negative number and
print an appropriate error message.
[9] Allow the user to use pow(x,i) to mean “Multiply x with itself i
times”; for example, pow(2.5,3) is 2.5*2.5*2.5. Require i to be an //we will do casting
integer using the technique we used for % (§6.5).
[10] Change the “declaration keyword” from let to #.
[11] Change the “quit keyword” from quit to exit. That will involve
defining a string for quit just as we did for let in §6.8.2.
*/

/*
	calculator08buggy.cpp

	Helpful comments removed.

	We have inserted 3 bugs that the compiler will catch and 3 that it won't.
*/



//Program gives unexpected output on giving absurdly big number as input, keeps repeating "Bad token" with seemingly no end
//If I multiplly by absurdly small numbers, it rounds it off to zero
//Declaring a variable automatically prints its value


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept> //For throwing runtime error
#include <cmath> //for fmod
#include <cctype> //and not ctype, for isalpha, isdigit

inline void error (const std::string &s) {

    throw std::runtime_error(s);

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
	{	std::cin.unget(); //unget and putback are similar, unget puts the last read char back, takes no argument, unlike putback
	double val;
	std::cin >> val;
	return Token(number, val);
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

/*
Only primary's grammar has changed slightly

Primary
	"(" expression ")"
	sqrt "(" expression ")"
	- primary
	+ primary
*/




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
const std::string result = "= ";

void calculate()
{
	while (true) try {
		std::cout << prompt;
		Token t = ts.get();
		while (t.kind == print) t = ts.get();
		if (t.kind == quit) return;
		ts.unget(t);
		std::cout << result << statement() << '\n';
	}
	catch (std::runtime_error& e) {
		std::cerr << e.what() << '\n';
		clean_up_mess();
	}
}

int main()

try {
	define_name("k", 1000);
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