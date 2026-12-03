/*
Improve print_until_s() from §7.4.2. Test it. What makes a good set of
test cases? Give reasons. Then, write a print_until_ss() that prints
until it sees a second occurrence of its quit argument.

*/
#include <iostream>
#include <vector>
#include <string>

using std::string;
using std::vector;
using std::cout;

void print_until_s(vector<string> v, string quit)
// print until the string called "quit" is found
{
for (string s : v) {
if (s==quit)
return;
cout << s << '\n';
}
}

//good test cases test it with wrong input, ie non strings, and different cases of the quit string, etc, try to put strings after quit & check if it will print those, or not put quit at all, and so on

void print_until_ss (const vector<string>& v,const string& quit) {
    int occurences = 0;
    for (string s : v) {
        if (s==quit) {
            occurences++;
            if (occurences == 2) return;
            else continue;
           }
    cout << s << '\n';
}

}

int main () {
vector<string> words = {"We", "live", "in", "a", "twilight", "world", "quit", "There", "are", "no", "friends", "at", "dusk", "quit"};
print_until_ss(words, "quit");
return 0;
}