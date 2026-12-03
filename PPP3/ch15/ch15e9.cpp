/*
Look at your solution of exercise 6. Is there any way that input
could get the array to over-flow; that is, is there any way you could
enter more characters than you allocated space for (a serious error)?
Does anything reasonable happen if you try to enter more characters
than you allocated?

*/

/*
Probably not.
If we try to enter more character than allocated, it will result in undefined behaviour.
*/
#include <iostream>
using std::cin;

int main () {
    char *ch = new char[1];
    cin >> *ch;
    int sz;

    for (int i = 0; *(ch + i) != '!'; i++) {
        char *copy = new char[i+2]; //copy big enough for old chars + new;
        
        for (int j = 0; j <= i; j++) { //copy existing chars
            copy[j] = *(ch + j);
        } 

        cin.get(*(copy + i + 1)); //read new char directly in copy

        delete[] ch;

        ch = copy; //Now ch points to copy, so copy is now the new array

        sz = i + 1;
    }
    
    ch[sz] = '\0'; //null terminator
    std::cout << ch;

    delete[] ch;
    return 0;
}