/*
Write a program that plays the game “Rock, Paper, Scissors.” If you
are not familiar with the game do some research (e.g., on the Web
using Google). Research is a common task for programmers. Use a
switch-statement to solve this exercise. Also, the machine should
give random answers (i.e., select the next rock, paper, or scissors
randomly). Real randomness is too hard to provide just now, so just
build a vector with a sequence of values to be used as “the next
value.” If you build the vector into the program, it will always play
the same game, so maybe you should let the user enter some values.
Try variations to make it less easy for the user to guess which move
the machine will make next.

*/

#include <iostream>
#include <string>
#include <vector>

int main () {
std :: vector < char> responses = { 's', 'r', 'p', 'r', 'r', 's', 'p', 's', 'r', 'r', 'p' };
int wins = 0, losses = 0;
std :: cout << "Rock(r), Paper(p), Scissors(s), first to get 3 victories wins\n";

for ( int i = 0;; ) {
char move, resp;

if (wins == 3) {
    std :: cout << "You win!!\n"; break;
}
else if (losses == 3) {
std :: cout << "You lose!!\n"; break;
}

std :: cout << "Your move: \n";
std :: cin >> move;

if (i == responses.size()) i = 0;
resp = responses[i++]; 
std :: cout << "Response :" << resp <<'\n';

switch (move) {
case 'r' : if (resp == 'p') losses++;
           else if (resp == 's') wins++; break;
case 'p' : if (resp == 's') losses++;
           else if (resp == 'r') wins++; break;
case 's': if (resp == 'r')  losses++;
          else if (resp == 'p') wins++; break;
default : std :: cout << "Invalid move, try again (use lowercase letters only)\n"; break;

}
std :: cout << "Wins: " << wins << "\nLosses: " << losses << '\n';


}


return 0;
}