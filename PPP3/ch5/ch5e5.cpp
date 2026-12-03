/*
Write a grammar for bitwise logical expressions. A bitwise logical
expression is much like an arithmetic expression except that the
operators are ! (not), ˜ (complement), & (and), | (or), and ˆ (exclusive
or). Each operator does its operation to each bit of its integer
operands (see PPP2.§25.5). ! and ˜ are prefix unary operators. A ˆ
binds tighter than a | (just as * binds tighter than +) so that x|yˆz
means x|(yˆz) rather than (x|y)ˆz. The & operator binds tighter than ˆ so
that xˆy&z means xˆ(y&z).

*/

/*

Now we have:
"!" -: not  Prefix.
Logical NOT
 Evaluates an entire expression as true or false. If the value is non-zero, it returns 0 (false); if the value is 0, 
 it returns 1 (true).
This will probably be with uh primary

"~" -: complement   Prefix
Bitwise NOT
 A unary operator that flips every single bit of the number, turning 0 to 1 and 1 to 0.
 Use in expression
 Expression can take prefix

"&" -: and      Highest precedence, even higher than ^
: Compares two bits and returns 1 only if both bits are 1; otherwise, it returns 0.
Use this on primary
primary can take postfix

"|" -: or
 Compares two bits and returns 1 if at least one of the bits is 1.
 Use in expression
 expression can also take postfix

"^" -: exxlusive or //doubt     Higher precedence than |, like * > +
: Compares two bits and returns 1 if the bits are different (one is 0 and the other is 1), and 0 if they are the same.
Use in term, ok postfix

/-------------------------------------------------------------------------------------------------------------------------------

Bitwise Grammar, 4th attempt (here we go)

Actually unary operators have the highest precedence

Expression //Will deal with low precedence operators
    Term
    Expression | Term //"or" gives either 1 or 0, also this instead of Term | Term allows for recursion

Term  //Will deal with ^ operator, which has higher precedence than ~ ans |
    Primary2 
    Term^Primary2 (this allows it to be  recursive, and does not limit it to just 2 numbers) 

Primary2 //separate to make it clear that & has high precedence
     Primary2 & Primary  //and not Number&Number, Primary2&Primary allows for recursions, which doesn't limit it just 2 numbers

Primary //Will deal with high precedence operators, ~ and !
    Number or bit(1, 0)
    "(" Expression ")"
    ~Primary  //complement, gives either 1 or 0
    !Primary

/-----------------------------------------------------------------------------------------------------------------------------





For arithmetic

Expression
    Term
    Expression "+" Term
    Expression "-" Term

Term
    Primary
    Term "*" Primary
    Term "/" Primary

Primary
    Number
    "(" EXpression ")"

Number
    Floating-point literal

*/