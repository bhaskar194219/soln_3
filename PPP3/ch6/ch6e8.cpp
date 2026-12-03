/*
The grammar in §6.6.4 is incomplete (we did warn you against
overreliance on comments); it does not define sequences of
statements, such as 4+4; 5−6;, and it does not incorporate the
grammar changes outlined in §6.8. Fix that grammar. Also add
whatever you feel is needed for that comment as the first comment
of the calculator program and its overall comment

*/

/* (The grammar in question)

The grammar for input is:

Statement:
    Expression
    Print
    Quit
Print:
    ";"
Quit:
    "q"
Expression:
    Term
    Expression "+" Term
    Expression "-" Term
Term:
    Primary
    Term "*" Primary
    Term "/" Primary
    Term "%" Primary
Primary:
    Number
    "(" Expression ")"
    "-" Primary
    "+" Primary
Number:
    floating-point-literal


Grammar changes in 6.8:

Calculation:
    Statement
    Print
    Quit
    Calculation Statement
Statement:
    Declaration
    Expression
Declaration:
    "let" Name "=" Expression

*/

/*
solution:

Expression:
    Term
    Expression "+" Term
    Expression "-" Term
Term:
    Primary
    Term "*" Primary
    Term "/" Primary
    Term "%" Primary
Primary:
    Number
    "(" Expression ")"
    "-" Primary
    "+" Primary
Number:
    floating-point-literal

Calculation:
    Statement
    Print
    Quit
    Calculation Statement Print //so prints after evaluating each expression
Print:
    ";"
Quit:
    "q"
Statement:
    Declaration
    Expression

Declaration:
    "let" Name "=" Expression

*/