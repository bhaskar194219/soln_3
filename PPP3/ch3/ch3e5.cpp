/*
Write a program to play a numbers guessing game. The user thinks
of a number between 1 and 100 and your program asks questions to
figure out what the number is (e.g., “Is the number you are thinking
of less than 50?”). Your program should be able to identify the
number after asking no more than seven questions.

*/

#include <iostream>
#include <vector>

int main () {
std :: cout << "Guessing game, Think a number between 1 and 100 (both inclusive) \n";
bool resp;

/*idea: 
 keep two variables, start and end, and on yes or no, change their values, eg initially its 1 and 100, keep looping until
 start = end. 
 ie intially 1 and 100, avg is [101/2] is 50, if yes then start = 1, end = 49, else start = 50, end = 100
 and so on
 i think just asking is less than <> will work, no need to ask greater than
*/

std :: cout << "\nNote: Enter 1 for yes, 0 for no\n";
int n = 100, start = 1, end = n;
for( int i = 0; i < 7 ; i++) {
   
    if (end - start != 1) {
        std :: cout << "Is the number you are thinking of less than " << (start + end)/2 << '\n';
        std :: cin >> resp;
        if (resp) {
             end = (start + end)/2 - 1;                    
        
    }
        else {
            start = (start + end + 1)/2;
    }
    }
    else {
            std :: cout << "Is " << start << " the number you are thinking of?\n";
            std :: cin >> resp;
            std :: cout << "The guessed number is " << ( (resp) ? start : end ) << '\n'; break;
     }

}


return 0;
}