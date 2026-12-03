/*
What does that list of differences mean in real code? For each of
char[], vector<char>, list<char>, and string, define one with the value
"Hello", pass it to a function as an argument,
write out the number of characters in the string passed, try to compare it to "Hello" in that
function (to see if you really did pass "Hello"), and compare the
argument to "Howdy" to see which would come first in a dictionary.
Copy the argument into another variable of the same type.

*/

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <cstring>

void char_intake (const char* a)
{
    std::cout << strlen(a) << '\n';
    if (strcmp("Hello", a) == 0) std::cout << "Successfully passed \"Hello\" as input\n";
    else std::cout << "Bad input\n";
    if (strcmp(a, "Howdy") < 0) std::cout << "Hello is lexographically earlier than Howdy\n";
    else std::cout << "Howdy is lexographically earlier than Hello\n";

    size_t len = strlen(a);
    char copy[len];
    strcpy(copy, a);


}

void vector_intake (std::vector<char> word) {
    std::cout << word.size() << '\n';
    std::string s;
    for (char ch: word) {
        s += ch;
    }
    if (s == "Hello") std::cout << "Successfully passed\n";
    else std::cout << "Bad input\n";
    if (s < "Howdy") std::cout << "Hello is lexographically earlier than Howdy\n";
    else std::cout << "Howdy is lexographically earlier than Hello\n";

    std::vector<char> copy = word;
} 

void list_intake (std::list<char> word) {
    std::cout << word.size() << '\n';
    std::string s;
    for (char ch: word) {
        s += ch;
    }
    if (s == "Hello") std::cout << "Successfully passed\n";
    else std::cout << "Bad input\n";
    if (s < "Howdy") std::cout << "Hello is lexographically earlier than Howdy\n";
    else std::cout << "Howdy is lexographically earlier than Hello\n";

    std::list<char> copy = word;
}

void string_intake (const std::string& word) {
    std::cout << word.size() << '\n';
    if (word == "Hello") std::cout << "Successfully passed\n";
    else std::cout << "Bad input\n";
    if (word < "Howdy") std::cout << "Hello is lexographically earlier than Howdy\n";
    else std::cout << "Howdy is lexographically earlier than Hello\n";

    std::string copy = word;
}

int main () {
    char char_arr[] = "Hello";
    std::vector<char> vector_store = {'H', 'e', 'l', 'l', 'o'};
    std::string s = "Hello";
    std::list<char> list_store = {'H', 'e', 'l', 'l', 'o'};

    char_intake(char_arr);
    vector_intake(vector_store);
    list_intake(list_store);
    string_intake(s);

    return 0;
}


//Not doing last try this since its repetetive