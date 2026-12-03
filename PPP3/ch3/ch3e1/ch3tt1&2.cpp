#include <iostream>
#include <string>

int main () {
double y, k, p, s; //1 yen = $0.0061, 1 kroner = $0.1, 1 pound = $1.34, 1 swiss franc = $1.23
char ch;
    std :: cout << "\nEnter the 1st letter of currency unit to be converted ";
    std :: cin >> ch;

    switch (ch) {
    case 'y': std :: cout << "\nEnter yen: ";
              std :: cin >> y;
              std :: cout << "\nDollars equivalent: " << y*0.0061; break;

    case 'k': std :: cout << "\nEnter kroners: ";
              std :: cin >> k;
              std :: cout << "\nDollars equivalent: " << k*0.1 ; break;

    case 'p': std :: cout << "\nEnter pounds: ";
              std :: cin >> p;
              std :: cout << "\nDollars equivalent: " << p*1.34; break;

    case 's': std :: cout << "Enter swiss francs: ";
              std :: cin >> s;
              std :: cout << "\nDollars equivalent: " << s*1.23; break;

    default: std :: cout << "\nNo data available";
    }

    
    

    

return 0;
}