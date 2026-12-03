/*
Write a binary search function for a vector<int> (without using the
standard one). You can choose any interface you like. Test it. How
confident are you that your binary search function is correct? Now
write a binary search function for a list<string>. Test it. How much
do the two binary search functions resemble each other? How much
do you think they would have resembled each other if you had not
known about the STL?

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <iterator>
#include <concepts>
#include <algorithm>
#include <list>

//90% confident that it is correct
/*
They resemble each other almost exactly, but the list version is VERY slow
If i had not used STL, they would look very different, i would move using p = p->succ;  etc

DON'T use Binary Search on List
*/

bool bin_search_lst (const std::list<int>& v, int a) {
    //cannot do subscripting here
    //use begin, and advance, yes!
    size_t pos = 0;
    size_t first = 0, last = v.size();
    for (pos = (first+last)/2 ; first < last; ) {
        //If we want subscripting, define a class custom_list
        auto p = v.begin();
        std::advance(p, pos);
        int val = *p;
        if (val > a) {
            last = pos;
            pos = (first + last)/2;
        }
        else if (val < a) {
            first = pos + 1;
            pos = (first + last)/2;
        }
        else {
            return true;
        }
    }
    return false;
}

bool bin_search_vec (const std::vector<int>& v, int a) { //NEed way to break loop
    size_t pos = 0;
    size_t first = 0, last = v.size();
    for ( pos = (first + last)/2 ; first < last ; ) {
        // if ((first + last)/2 == first && v[first] != a) break; //would have to do this if first = pos; instead of first = pos + 1;
        if (v[pos] > a) {
            //delete right, go to left half middle
            last = pos;
            pos = (first + last)/2;
        }
        else if (v[pos] < a) {
            //delete left, go to left half middle
            first = pos + 1; //so that loop naturally ends
            pos = (first + last)/2;

        }
        else {
            return true;
        }
       
    }
    return false;
}

int main () {
    std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    if (bin_search_vec(v, 5)) std::cout << "5 is present in vector\n";
    else std::cout << "5 is absent from vector\n";
    if (bin_search_vec(v, 11)) std::cout  << "11 is present in vector\n";
    else std::cout << "11 is absent from vector\n";

    std::list<int> lst = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    if (bin_search_lst(lst, 7)) std::cout << "7 is present in list\n";
    else std::cout << "7 is not present in list\n";
    if (bin_search_lst(lst, 12)) std::cout << "12 is present in list\n";
    else std::cout << "12 is not present in list\n";

    return 0;
}