/*
See what happens if you give the standard-library function strcmp() a
pointer argument that is not a C-style string.

*/

/*
My compiler simply rejects it
And if i trick it into taking fake strings, it shows undefined behaviour
*/

#include <iostream>
#include <cstring>
#include <string>

int main () {
    char fake_string[3] = {'b', 'a', 'd'};
    char fake2[3] = {'b', 'a', 'd'};
    std::cout << strcmp(fake_string, fake2) << '\n';
    return 0;
}