/*
Below are 25 code fragments. Each is meant to be inserted into this
“scaffolding”:
#include "PPP.h"
int main()
try{
<<your code here>>
return 0;
}
catch (exception& e){
cerr << "error: " << e.what() << '\n';
return 1;
}
catch (...) {
cerr << "Oops: unknown exception!\n";
return 2;
}
Each has zero or more errors. Your task is to find and remove all errors in each program. When you have removed those bugs, the 
resulting program will compile, run, and write “Success!” Even if you think you have spotted an error, you still need to enter 
the (original, unimproved) program fragment and test it; you may have guessed wrong about what the error is, or there may be more 
errors in a fragment than you spotted. Also, one purpose of this drill is to give you a feel for how your compiler reacts to 
different kinds of errors. Do not enter the scaffolding 25 times – that’s a job for cut and paste or some similar “mechanical” 
technique. Do not fix problems by simply deleting a statement; repair them by changing, adding, or deleting a few characters.
[1] Cout << "Success!\n";
[2] cout << "Success!\n;
[3] cout << "Success" << !\n"
[4] cout << success << ’\n’;
[5] string res = 7; vector<int> v(10); v[5] = res; cout << "Success!\n";
[6] vector<int> v(10); v(5) = 7; if (v(5)!=7) cout << "Success!\n";
[7] if (cond) cout << "Success!\n"; else cout << "Fail!\n";
[8] bool c = false; if (c) cout << "Success!\n"; else cout << "Fail!\n";
[9] string s = "ape"; boo c = "fool"<s; if (c) cout << "Success!\n";
[10] string s = "ape"; if (s=="fool") cout << "Success!\n";
[11] string s = "ape"; if (s=="fool") cout < "Success!\n";
[12] string s = "ape"; if (s+"fool") cout < "Success!\n";
[13] vector<char> v(5); for (int i = 0; 0<v.size(); ++i) ; cout << "Success!\n";
[14] vector<char> v(5); for (int i = 0; i<=v.size(); ++i) ; cout << "Success!\n";
[15] string s = "Success!\n"; for (int i = 0; i<6; ++i) cout << s[i];
[16] if (true) then cout << "Success!\n"; else cout << "Fail!\n";
[17] int x = 2000; char c = x; if (c==2000) cout << "Success!\n";
[18] string s = "Success!\n"; for (int i = 0; i<10; ++i) cout << s[i];
[19] vector v(5); for (int i = 0; i<=v.size(); ++i) ; cout << "Success!\n";
[20] int i = 0; int j = 9; while (i<10) ++j; if (j<i) cout << "Success!\n";
[21] int x = 2; double d = 5/(x−2); if (d==2*x+0.5) cout << "Success!\n";
[22] string<char> s = "Success!\n"; for (int i = 0; i<=10; ++i) cout << s[i];
[23] int i = 0; while (i<10) ++j; if (j<i) cout << "Success!\n";
[24] int x = 4; double d = 5/(x−2); if (d=2*x+0.5) cout << "Success!\n";
[25] cin << "Success!\n";

*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

int main () 
try {
/*
[1] Cout << "Success!\n";
std :: cout << "Success!\n";
*/

/*
[2] cout << "Success!\n;
std :: cout << "Success!\n";
*/

/*
[3] cout << "Success" << !\n"
std :: cout << "Success" << "!\n";
*/

/*
[4] cout << success << ’\n’;
std :: cout << "Success!" << '\n';
*/

/*
[5] string res = 7; vector<int> v(10); v[5] = res; cout << "Success!\n";

while declaring vector of n elements, use parentheses () & NOT []
std :: vector <std:: string> v [10]; creates an ARRAY OF VECTORS, and not what we wanted

std :: string res = "7"; std :: vector <std::string> v(10); v[5] = res; std :: cout << "Success!\n";
*/

/*
[6] vector<int> v(10); v(5) = 7; if (v(5)!=7) cout << "Success!\n";

std :: vector <int> v (10); v[5] = 7; if (v[5] == 7) std :: cout << "Success!\n";
*/

/*
[7] if (cond) cout << "Success!\n"; else cout << "Fail!\n";
if (1) std :: cout << "Success!\n"; else std :: cout << "Fail!\n";
*/

/*
[8] bool c = false; if (c) cout << "Success!\n"; else cout << "Fail!\n";
bool c = false; if (!c) std :: cout << "Success!\n"; else std :: cout << "Fail!\n";
*/

/*
[9] string s = "ape"; boo c = "fool"<s; if (c) cout << "Success!\n";
std :: string s = "ape"; bool c = ("fool" > s); if (c) std :: cout << "Success!\n";
*/

/*
[10] string s = "ape"; if (s=="fool") cout << "Success!\n";
std :: string s = "ape"; if (s != "fool") std :: cout << "Success!\n";
*/

/*
[11] string s = "ape"; if (s=="fool") cout < "Success!\n";
std :: string s = "ape"; if (s != "fool") std :: cout << "Success!\n";
*/

/*
[12] string s = "ape"; if (s+"fool") cout < "Success!\n";
std :: string s = "ape"; if (s != "fool") std :: cout << "Success!\n";
*/

/*
[13] vector<char> v(5); for (int i = 0; 0<v.size(); ++i) ; cout << "Success!\n";
std :: vector <char> v (5); for (int i = 0 ; i < v.size(); ++i); std :: cout << "Success!\n";
*/

/*
[14] vector<char> v(5); for (int i = 0; i<=v.size(); ++i) ; cout << "Success!\n";
std :: vector <char> v(5); for (int i = 0; i < v.size(); ++i ); std :: cout << "Success!\n";
*/

/*
[15] string s = "Success!\n"; for (int i = 0; i<6; ++i) cout << s[i];
std :: string s = "Success!"; for (int i = 0; i < 8; ++i) std :: cout << s[i]; std :: cout << '\n';
*/

/*
[16] if (true) then cout << "Success!\n"; else cout << "Fail!\n";
if (true) std :: cout << "Success!\n"; else std :: cout << "Fail!\n";
*/

/*
[17] int x = 2000; char c = x; if (c==2000) cout << "Success!\n";
int x = 20; char c = (char)x; if ((int)c == 20) std :: cout << "Success!\n"; 
*/

/*
[18] string s = "Success!\n"; for (int i = 0; i<10; ++i) cout << s[i];
std :: string s = "Success!"; for (int i = 0; i < 8; ++i) std :: cout << s[i]; std :: cout << '\n';
*/

/*
[19] vector v(5); for (int i = 0; i<=v.size(); ++i) ; cout << "Success!\n";
std :: vector <int> v(5); for (int i = 0; i < v.size(); ++i); std :: cout << "Success!\n";
*/

/*
[20] int i = 0; int j = 9; while (i<10) ++j; if (j<i) cout << "Success!\n";
int i = 0, j = 9; while (i < 10) {i++; --j;} if (j < i) std :: cout << "Success!\n";
*/

/*
[21] int x = 2; double d = 5/(x−2); if (d==2*x+0.5) cout << "Success!\n";
int x = 2; double d = 5 - (double)(x)/4; if (d == 2*x + 0.5) std :: cout << "Success!\n";
*/

/*
[22] string<char> s = "Success!\n"; for (int i = 0; i<=10; ++i) cout << s[i];
std :: string s = "Success!"; for (int i = 0; i < 8; ++i) std :: cout << s[i]; std :: cout << '\n';
*/

/*
[23] int i = 0; while (i<10) ++j; if (j<i) cout << "Success!\n";
int i = 0, j = 0; while (i < 10) ++i; if (j < i) std :: cout << "Success!\n";
*/

/*
[24] int x = 4; double d = 5/(x−2); if (d=2*x+0.5) cout << "Success!\n";
int x = 4; double d = 5/(x-2); if (d == 2 + 0.5) std :: cout << "Success!\n";
*/

/*
[25] cin << "Success!\n";
std :: cout << "Success!\n";
*/
return 0;
}

catch (std :: runtime_error &e) {
std :: cerr << "Error: " << e.what() << '\n';
return 1;
}

catch (...) {
std :: cerr << "Oops: unknown exception!\n";
return 2;
}