/*
Revisit two programs you wrote for the exercises in §3 or Chapter 4.
Clean up that code according to the rules outlined in this chapter.
See if you find any bugs in the process

*/


//ch3

#include <iostream>
#include <string>
#include <vector>
#include <limits>

int is_seen (const std :: string &k, const std :: vector <std::string> &numbers ) {
int i = 0;
    for ( ; i < numbers.size(); i++) {
        if (numbers[i] == k) return i;
    }
return -1;
}

int find_median () 
{
std :: string word;
std :: vector <std::string> sentence;
std :: vector <int> copy;

std :: cout << "\nEnter a sequence of words\n";

std :: string max , min;

while (  std :: cin >> word ) {
    if (sentence.size() == 0) {
        max = word;
        min = word;
    }

    else {
    if (word > max) max = word;
    if (word < min) min = word;}

    int check = is_seen(word, sentence);

    if (check == -1) 
        {sentence.push_back(word); 
        copy.push_back(1);
        } 

    else { 
        int position = check;
        copy[position]++;

     } 

}

int max_position;
int max2 = std::numeric_limits<double>::lowest();

if (sentence.size() == 0) return -1;

for (int i = 0; i < copy.size(); i++) {
    if (copy[i] > max2)
         { max2 = copy[i]; max_position = i; }
    
}
int num = -1;
for ( int k : copy) {
    if (k>1) {
        num = k;
        break;
     }
}
if ( num == -1) {
    std :: cout << "Max: " << max << '\n'
                << "Min: " << min << '\n'
                << "Unique words, no mode\n";
    return 0;
}

 std :: cout << "Max: " << max << '\n'
             << "Min: " << min << '\n'
             << "The mode is " << sentence[max_position] << '\n'

 ;


return 0;
}

int main () {

    find_median();

return 0;
}



/*
//ch4
#include <iostream>

constexpr int Absolute_zero =  -273.15;
double c_to_k (double c)
{
    double k = c - Absolute_zero;
    return k;
}

void convert ()
{ 
    std::cout << "\nEnter temperature in degree celsisus\n";

    double c = 0;
    std :: cin >> c;

    double k = c_to_k(c);
    std :: cout << k << '\n' ;

}
int main () {
    convert();
    return 0;
}
*/