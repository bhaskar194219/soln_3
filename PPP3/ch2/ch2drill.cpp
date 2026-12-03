#include <iostream>
#include <string.h>

int main () {
int age = -1;
std :: string first_name, friend_name;

std :: cout << "Enter the name of the person you want to write to: ";
std :: cin >> first_name;

std :: cout << "Enter friend's name: ";
std :: cin >> friend_name;

do {
std :: cout << "Enter age of recipient: ";
std :: cin >> age;
if (age <= 0 || age >= 110) std :: cout << "You're kidding!\n";
}
while (age <= 0 || age >= 110);


std :: cout << "\nDear " <<first_name <<",\n" 
            << "How are you? I am fine. I miss you.\n"    
            << "How's life been lately? Are you available for a meetup this fall?\n"
            << "Have you seen " <<friend_name << " lately?\n"
            << "I hear you just had a birthday and you are " <<age << " years old.\n";

if (age < 12) std :: cout << "Next year you will be " << age+1 << "\n";
else if (age == 17) std :: cout << "Next year you will be able to vote.\n";
else if (age > 70) std :: cout << "Are you retired?\n";

std :: cout << "Yours sincerely\n\n\nJohn Doe\n";



return 0;
}