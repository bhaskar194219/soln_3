/*

[11] Defining a data type Point that has two coordinate members x and y.
Define << and >> for Point as discussed in §9.3.1.

[12] Using the code and discussion in §9.3.1, prompt the user to input
seven (x,y) pairs. As the data is entered, store it in a vector<Point>
called original_points.

[13] Print the data in original_points to see what it looks like.

[14] Open an ofstream and output each point to a file named mydata.txt.
We suggest the .txt suffix to make it easier to look at the data with
an ordinary text editor if you are using Windows.

[15] Open an ifstream for mydata.txt. Read the data from mydata.txt and
store it in a new vector called processed_points.

[16] Print the data elements from both vectors.

[17] Compare the two vectors and print “Something’s wrong!” if the
number of elements or the values of elements differ.

*/



#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <ios>
#include <format>
#include <chrono>
#include <cctype>
#include <iomanip>
#include <fstream>

using std::cout;
using std::vector;
using std::string;
using std::runtime_error;
using std::cin;
using std::dec;
using std::hex;
using std::oct;
using std::istream;
using std::ostream;
using std::setw;
using std::setprecision;

inline void error (const string& s) {
    throw runtime_error(s);
}

struct Point {
int x;
int y;
};

ostream& operator<< (ostream& os,const Point& p) {
    os << '(' << p.x << ',' << p.y << ')'; 
    return os;
}

bool operator== (vector<Point> p1, vector<Point> p2) {
    if (p1.size() != p2.size()) return false;
    for (int i = 0; i < p1.size(); i++) {
        if (p1[i].x != p2[i].x || p1[i].y != p2[i].y) return false;
    }
    return true;
}

bool operator!=  (vector<Point> p1, vector<Point> p2) {
    return (!(p1 == p2));
}

/*
istream& operator>> (istream& is, Point& p) {
    is >> p.x >> p.y;
    return is;
}
*/

istream& operator>> (istream& ifs, Point& p) {
    char ch1, ch2, ch3;
    int x1, y1;
    ifs >> ch1 >> x1 >> ch2 >> y1 >> ch3;
    if (!ifs || ch1 != '(' || ch2 != ',' || ch3 != ')') error("Bad input");
    p.x = x1;
    p.y = y1;
    return ifs;
}


vector<Point> original_points;

int main () 
try {
    cout << "Enter 7 (x, y) pairs: \n";
    for (int i = 0; i < 7; ) {
        Point p;
        cin >> p;
        if (!cin) error("Bad input\n");
        original_points.push_back(p);
        i++;
    }
/*
    for (const Point& p: original_points) {
        cout << p;
    }
*/

    std::ofstream ofs {"mydata.txt"};
    if (!ofs) error("Can't open file");

    for (const Point& p: original_points) {
        ofs << p << '\n';
    }
    ofs.close();

    std::ifstream ifs {"mydata.txt"};
    if (!ifs) error("Can't open file");
    vector<Point> processed_points;

    for (int i = 0; i < 7; ) {
        Point p;
        ifs >> p;  
        if (!ifs) error("Bad input");
        processed_points.push_back(p);        
        i++;      
    }

    ifs.close();

    if (processed_points != original_points) cout << "Something's wrong!\n";

    cout << "\nOriginal points vector: \n";
    for (const Point& p:original_points) {
        cout << p << '\n';
    }

    cout << "\nProcessed points vector: \n";
    for(const Point& p:processed_points) {
        cout << p << '\n';
    }


    return 0;
}
catch (runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}