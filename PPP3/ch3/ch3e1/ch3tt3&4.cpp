#include <iostream>

int main () {
for(int i = 0; i < 26; i++) {
 char letter = 'a' + i;
 int value = letter;
 std :: cout << letter <<'\t' << value << '\n';

}

return 0;
}