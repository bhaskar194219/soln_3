/*
Modify the calculator program from Chapter 6 to make the input
stream an explicit parameter (as shown in §7.4.8), rather than
simply using cin. Also give the Token_stream constructor (§6.8.2) an
istream& parameter so that when we figure out how to make our own
istreams (e.g., attached to files), we can use the calculator for those.
Hint: Don’t try to copy an istream.
*/

//i don't know about istream, so im using gemini now to guide me on that
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept> //For throwing runtime error
#include <cmath> //for fmod
#include <cctype> //and not ctype, for isalpha, isdigit

inline void error (const std::string &s) {

    throw std::runtime_error(s);

}

    bool yes = true;
    bool no = false;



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
	Token_stream(std::istream& s): is{s}, full{0}, buffer{0} { } //"is" refers to input stream, can keep whatever name we like

	Token get();
	void unget(Token t) 
        { buffer = t; full = true; }
	void ignore(char); //its function is to assist clean_up_mess, since it won't throw exception while looking for next semicolon

private:
    std::istream& is; //the reference to the input stream we are using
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
const char modify = 'm';
const char constant = 'c';
const char helper = 'H';

//name = value, use set_value to change, no need of separate const char for it

Token Token_stream::get()
{ //now we will replace all instances of std::cin with "is"
	if (full) { full = false; return buffer; }
	char ch;
	is >> ch;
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
    is.unget(); //unget and putback are similar, unget puts the last read char back, takes no argument, unlike putback
	double val;
	is >> val;
	return Token(number, val);
	}
	case '#': return Token(let);
	default:
		if (isalpha(ch)) {
			std::string s; //starting with isalpha first makes sure that the name starts with a letter only
			s += ch;
			while (std::cin.get(ch) && (isalpha(ch) || isdigit(ch))) 
                s += ch;
			is.unget(); //putback the last read ch into the input stream
			
			if (s == "exit") return Token(quit);
			if (s == "sqrt") return Token(sqrt1); //for sqroot fn
			if (s == "pow" ) return Token(pow1);
            if (s == "modify") return Token(modify);
            if (s == "const") return Token(constant);
            if (s == "h" || s == "H") return Token(helper);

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
	while (is >> ch)
		if (ch == c) return; //skip ahead until c is found, we will use this for clean_up_mess for c = ;
}

class Variable {
public:
    std::string name;
	double value;
    bool constant;
	Variable(std::string n, double v): name{n}, value{v}, constant{false} { } //constructor for variable
    Variable(std::string n, double v, bool r): name{n}, value{v}, constant{r} { } //constructor to explicitly mention whether we can modify it or not 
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
			if (names[i].constant == true) error("cannot modify constant value");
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

void define_name (const std::string &s, double n, bool r) {
	names.push_back(Variable(s, n, r));
}


double expression(Token_stream& ts); //declaring prototype of expression first so that primary can call it

/*
Only primary's grammar has changed slightly

Primary
	"(" expression ")"
	sqrt "(" expression ")"
	- primary
	+ primary
*/




double primary(Token_stream& ts) //deals with high precedence operators, like unary +, -, sqrt, and pow
{
	Token t = ts.get();
	switch (t.kind) {
	case '(':
	{	double d = expression(ts);
	t = ts.get();
	if (t.kind != ')') error("')' expected");
    return d;
	}
	case '-':  //unary minus, to handle negative numbers
		return -primary(ts);
	case '+': 	//unary plus
		return primary(ts);

/*
statement will call expression, which calls term, which calls primary, then our sqrt is executed

*/

	case sqrt1: //now check for (, then expression, then )
	{
		t = ts.get();
		if (t.kind != '(') error("'(' expected");
		double d = expression(ts);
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
		double z = expression(ts); //for x
		t = ts.get();
		if (t.kind != ',') error ("',' expected");
		double r = expression(ts);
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

double term(Token_stream& ts) //handles *, /, and %
{
	double left = primary(ts);
	while (true) {
		Token t = ts.get();
		switch (t.kind) {
		case '*':
			left *= primary(ts);
			break;
		case '/':
		{	double d = primary(ts);
		if (d == 0) error("divide by zero");
		left /= d;
		break;
		}
        case '%': {
            double d = primary(ts);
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

double expression(Token_stream& ts)
{
	double left = term(ts);
	while (true) {  //keep checking for + - just after term until none are left
		Token t = ts.get();
		switch (t.kind) {

		case '+':
			left += term(ts);
			break;

		case '-':
			left -= term(ts);
			break;
        
		default:
			ts.unget(t);
			return left;
		}
	}
}

double declaration(bool is_constant, Token_stream& ts) //used after we detect token for "let", bool will let us know if its a constant declaration
{
	Token t = ts.get();
	if (t.kind != 'a') error("name expected in declaration");
	std::string name = t.name;
	if (is_declared(name)) error(name + " declared twice");
	Token t2 = ts.get();
	if (t2.kind != '=') error("= missing in declaration of " + name);
	double d = expression(ts);

	(is_constant) ? names.push_back(Variable(name, d, yes)): names.push_back(Variable(name, d, no));
	return d;
}

double statement(Token_stream& ts) //first check if "let" token is found, if so check for declaration, else just return expression
{
	Token t = ts.get();
	switch (t.kind) {
	case let: 
		return declaration(no, ts);
    case constant:
        return declaration(yes, ts);
    
	case modify: //t.kind is name, problem, for any name 
        {   t = ts.get();
            if (t.kind != name) error("expected name");
            if (!is_declared(t.name)) error("attempting to modify undeclared variable");

            Token t1 = t; //to save the name
            t = ts.get();
            if (t.kind != '=') {
                ts.unget(t);
                error("'=' expected");}
            double value = expression(ts);
            set_value(t1.name, value);
            return value;

        }
    //put here, set value, ie changing the value
	default:
		ts.unget(t);
		return expression(ts);
	}
}

void clean_up_mess(Token_stream& ts)  //after error in calculate(), we don't want program to terminate
{
	ts.ignore(print);
}

//use const to make code more readable
const std::string prompt = "> "; 
const std::string result = "= ";

void calculate(Token_stream& ts)
{   
	while (true) try {
		std::cout << prompt;
		Token t = ts.get();
        if (t.kind == helper) {
            std::cout << "Calculator Guide\n"
                      << "'>' refers to prompt, and '=' refers to result\n"
                      << "To end an expression and print it, enter ;, to exit, enter exit\n"
                      << "You may evaluate multiple expressions by indicating end of each by a semicolon\n"                   
                      << "we can handle +, -, *, % and / operator, as well as sqrt(n) & pow(x, i) (to raise x to power i) functions, also use parentheses () for grouping\n"
                      << "To declare a variable, type \"# name = value\"\n"
                      << "To declare constants, type \"const name = value\"\n"
                      << "To modify a non constant variable, type \"modify name = new_value\"\n"
                      ;
            continue;
        }

		while (t.kind == print) t = ts.get();
		if (t.kind == quit) return;
		ts.unget(t);
		std::cout << result << statement(ts) << '\n';
	}
	catch (std::runtime_error& e) {
		std::cerr << e.what() << '\n';
		clean_up_mess(ts);
	}
}

int main()

try {
    Token_stream ts{std::cin}; //passing std::cin to the constructor as our input stream
    std::cout << "Enter h(or H) to view user manual\n";
	define_name("k", 1000, yes);
	calculate(ts);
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