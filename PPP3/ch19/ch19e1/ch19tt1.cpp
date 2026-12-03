/*
tt1
We left two potentially serious errors in this little program. One can
cause a crash, and the other will give wrong answers if high() is used in
many other programs where it might have been useful. The general
techniques that we describe below will make them obvious and show
how to systematically avoid them. For now, just find them and suggest
remedies.

double* high(double* first, double* last)
// return a pointer to the element in [first:last) that has the highest value
{   
    double h = -1;
    double* high;
    for (double* p = first; p!=last; ++p)
        if (h<*p) {
            high = p;
            h = *p;
    }

    return high;
}

int main () {
    double jack_data[] {1.2, 42.0, 34, 12.45};
    int jack_count = 4;
    vector<double> jill_data = {1, 32.1, 19.1, 99.99, 26.7};
    double* jack_high = high(jack_data,jack_data+jack_count);
    double* jill_high = high(&jill_data[0],&jill_data[0]+jill_data.size());


    return 0;
}

*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <limits>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

using std::vector;

double* high(double* first, double* last)
// return a pointer to the element in [first:last) that has the highest value
{   if (first == nullptr || last == nullptr || first == last) error("Bad input");
    double h = std::numeric_limits<double>::lowest();
    double* high = nullptr;
    for (double* p = first; p!=last; ++p)
        if (h<*p) {
            high = p;
            h = *p;
    }

    return high;
}

int main () {
    double jack_data[] {1.2, 42.0, 34, 12.45};
    int jack_count = 4;
    vector<double> jill_data = {1, 32.1, 19.1, 99.99, 26.7};
    double* jack_high = high(jack_data,jack_data+jack_count);
    double* jill_high = high(&jill_data[0],&jill_data[0]+jill_data.size());


    return 0;
}
