/*
Add a factorial operator: use a suffix ! operator to represent
“factorial.” For example, the expression 7! means 7 * 6 * 5 * 4 * 3 * 2 *1.
Make ! bind tighter than * and /; that is, 7*8! means 7*(8!) rather
than (7*8)!. Begin by modifying the grammar to account for a
higher-level operator. To agree with the standard mathematical
definition of factorial, let 0! evaluate to 1. 

Hint: The calculator functions deal with doubles, but factorial is defined only for ints,
so just for x!, assign the x to an int and calculate the factorial of that int.

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

/*
Required Change
Primary:
    Number
    '(' Expression ')'
    '{' Expression '}'
    Primary '!' <----- this sets the precedence higher, also since it is a postfix character, so we will have to look ahead
*/

void error (const std::string &s) {
    throw std::runtime_error(s);
}

//------------------------------------------------------------------------------

class Token{
public:
    char kind;        // what kind of token
    double value;     // for numbers: a value 
    Token(char ch)    // make a Token from a char
        :kind{ch}, value{0.0} { }
    Token(char ch, double val)     // make a Token from a char and a double
        :kind{ch}, value{val} { }
    Token() : kind{0}, value{0.0} { } //default constructor, important if you aren't always initializing it while declaring variables
};

//------------------------------------------------------------------------------

class token_stream {
public:
    Token get();      // get a Token (get() is defined elsewhere)
    void putback(Token t);    // put a Token back
    

private:
    bool full = false;        // is there a Token in the buffer?
    Token buffer;     // here is where we keep a Token put back using putback()
};



// The putback() member function puts its argument back into the Token_stream's buffer:
void token_stream::putback(Token t)
{
    if (full) 
        error("putback() into a full buffer");
    buffer = t;       // copy t to buffer
    full = true;      // buffer is now full
}

//------------------------------------------------------------------------------

Token token_stream::get()
{
    if (full) {       // do we already have a Token ready?
        // remove token from buffer
        full = false;
        return buffer;
    }

    char ch = 0;
    std::cin >> ch;    // note that >> skips whitespace (space, newline, tab, etc.)
    if (!std::cin) error("No input\n");

    switch (ch) {
    case '=':    // for "print"
    case 'x':    // for "quit"
    case '(': case ')': case '+': case '-': case '*': case '/': case '{': case '}': case '!':
    
        return Token{ch};        // let each character represent itself
    case '.':
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
    {
        std::cin.putback(ch);         // put digit back into the input stream
        double val;
        std::cin >> val;              // read a floating-point number
        return Token{'8', val};   // let '8' represent "a number"
    }
    default:
        error("Bad token");
        return Token('0');
    }
}

//------------------------------------------------------------------------------

token_stream ts;        // provides get() and putback() 

//------------------------------------------------------------------------------

double expression();    // declaration so that primary() can call expression()

//------------------------------------------------------------------------------

// deal with numbers and parentheses
double primary()
{   double left = 0;
    Token t = ts.get();
    switch (t.kind) {
    case '(':    // handle '(' expression ')'
    {
        double d = expression();
        left = d;
        t = ts.get();
        if (t.kind != ')') error("')' expected\n");
        break;
       
    }
    case '{': //handles '{' expression '}'
    {
        double d = expression();
        left = d;
        t = ts.get();
        if (t.kind != '}') error("'}' expected\n");
        break;
     
    }

    case '8':            // we use '8' to represent a number
        left = t.value;
        break;
        
    default:
        error("primary expected");
        return 0;
    }
    t = ts.get();
    if (t.kind == '!') {
        
        long long n = static_cast<int>(left);
        long long result = 1;
        for (int z = 0; z <= n; z++) {
            if (z == 0) ; //do nothing, 0! is 1
            else {
                result *= z;
            }
        }
        
        left = result;
        return left;
    }
    else {
        ts.putback(t);
        return left;
    };


}

//------------------------------------------------------------------------------

// deal with *, /
double term()
{
    double left = primary();
    Token t = ts.get();        // get the next token from token stream

    while (true) {
        switch (t.kind) {

        case '*':
            left *= primary();
            t = ts.get();
            break;
        case '/':
        {
            double d = primary();
            if (d == 0) error("divide by zero");
            left /= d;
            t = ts.get();
            break;
        }
        default:
            ts.putback(t);     // put t back into the token stream
            return left;
        }
    }
}

//------------------------------------------------------------------------------

// deal with + and -
double expression()
{
    double left = term();      // read and evaluate a Term
    Token t = ts.get();        // get the next token from token stream

    while (true) {
        switch (t.kind) {
        case '+':
            left += term();    // evaluate Term and add
            t = ts.get();
            break;
        case '-':
            left -= term();    // evaluate Term and subtract
            t = ts.get();
            break;
        default:
            ts.putback(t);     // put t back into the token stream
            return left;       // finally: no more + or -: return the answer
        }
    }
}

//------------------------------------------------------------------------------

int main()
try
{   double val = 0;
    std::cout << "\nWelcome to our simple calculator.\n"
              << "Please enter expressions using floating-point numbers.\n"
              << "Available operators are '+', '-', '*' and '/'.\n"
              << "Parentheses and braces are accepted.\n"
              << "Enter '=' to print now and enter 'x' to exit the program\n\n";

    while (std::cin) {
        Token t = ts.get();
        if (t.kind == 'x') break; // 'x' for quit
        if (t.kind == '=')    {    // '=' for "print now"
            std::cout << "=" << val << '\n';
        continue;}
        else
            ts.putback(t);
        val = expression();
    }
    
}
catch (std::runtime_error& e) {
    std::cerr << "error: " << e.what() << '\n';
    
    return -1;
}
catch (...) {
    std::cerr << "Oops: unknown exception!\n";
    
    return -2;
}

//------------------------------------------------------------------------------