/*
Write the function print_year() mentioned in §9.9.2.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <format>
#include <ios>
#include <cctype>

using std::string;
using std::vector;
using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::ifstream;
using std::ofstream;
using std::ios;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

const int not_a_reading = -7777; // less than absolute zero
const int not_a_month = -1;

struct Reading {
int day;
int hour;
double temperature;
};

struct Day {
vector<double> temp = vector<double>(24,not_a_reading); // 24 members, initialized to not_a_reading
};

struct Month { // a month of temperature readings
int month = not_a_month; // [0:11] January is 0
vector<Day> day = vector<Day>(32); // [1:31] one vector of r
};

struct Year { // a year of temperature readings, organized by month
int year; // positive == A.D.
vector<Month> month = vector<Month>(12); // [0:11] January is 0
};


istream& operator>>(istream& is, Reading& r)
// read a temperature reading from is into r. format:( 3 4 9.7 )
// check format, but don’t bother with data validity
{
char ch1;
if (is>>ch1 && ch1!='(') { // co
is.unget();
is.clear(ios::failbit);
return is;
}
char ch2;
if ((is >> r.day >> r.hour >> r.temperature >> ch2) && ch2!=')') // m
error("bad reading");
return is;
}

void end_of_loop(istream& ist, char term, const string& message)
{
if (ist.fail()) { // use term as terminator and/or separator
ist.clear();
char ch = 0;
if (ist>>ch && ch==term)
return; // all is fine
error(message);
}
}

constexpr int implausible_min = -200;
constexpr int implausible_max = 200;
bool is_valid(const Reading& r)
// a rough test
{
if (r.day<1 || 31<r.day)
return false;
if (r.hour<0 || 23<r.hour)
return false;
if (r.temperature<implausible_min|| implausible_max<r.temperature)
return false;
return true;
}

string str_lower(const string& s1) {
    string s = s1;
    for(char& ch: s) {
        ch = tolower(ch);
    }
    return s;
}

int month_to_int (const string& mm) {
    string m1 = str_lower(mm);
    vector<string> months = {"jan", "feb", "mar", "apr", "may", "jun", "jul", "aug", "sep", "oct", "nov", "dec"};
    for (int i = 0; i < months.size(); i++) {
        if (m1 == months[i]) return i;
    }
    return -1; //Not found
}


istream& operator>>(istream& is, Month& m)
// read a month from is into m. format: { month feb . . . }
{
char ch = 0;
if (is >> ch && ch!='{') {
is.unget();
is.clear(ios::failbit); // we failed to read a Month
return is;
}
string month_marker;
string mm;
is >> month_marker >> mm;
if (!is || month_marker!="month")
error("bad start of month");
m.month = month_to_int(mm);
int duplicates = 0;
int invalids = 0;
for (Reading r; is >> r; ) {
if (is_valid(r)) {

if (m.day[r.day].temp[r.hour] != not_a_reading)
++duplicates;

m.day[r.day].temp[r.hour] = r.temperature;
}
else
++invalids;
}
if (invalids)
error("invalid readings in month" + std::to_string(invalids));
if (duplicates)
error("duplicate readings in month" + std::to_string(duplicates));
end_of_loop(is,'}',"bad end of month");
return is;
}

istream& operator>>(istream& is, Year& y)
// read a year from is into y. format: { year 1972 ... }
{
char ch = 0;
is >> ch;
if (ch!='{') {
is.unget();
is.clear(ios::failbit);
return is;
}
string year_marker;
int yy = -1;
is >> year_marker >> yy;
if (!is || year_marker!="year")
error("bad start of year");
y.year = yy;
while(true) {
Month m; // get a clean m each time around
if(!(is >> m))
break;
y.month[m.month] = m;
}
end_of_loop(is,'}',"bad end of year");
return is;
}

void print_year (std::ostream& ofs, Year y) {
    ofs << "For year: " << y.year << '\n';
    for (const Month & m: y.month) {
        if (m.month == not_a_month) continue; // Skip empty months
        ofs << "Month: " << m.month << '\n';
        for (int z = 1; z < m.day.size(); z++) { //days 1-31
            for (int j = 0; j < 24; j++) {
                if (m.day[z].temp[j] != not_a_reading) {
                    ofs << "Day: " << z << " Hour[0-23]: " << j 
                        << " Temp: " << m.day[z].temp[j] << '\n';
                }
            }
        }
    }

}

int main () {
// open an input file:
cout << "Please enter input file name\n";
string iname;
cin >> iname;
ifstream ifs {iname};
if (!ifs)
error("can't open input file" +iname);
ifs.exceptions(ifs.exceptions()|ios::badbit); // throw for bad()
// open an output file:
cout << "Please enter output file name\n";
string oname;
cin >> oname;
ofstream ofs {oname};
if (!ofs)
error("can't open output file" + oname);
// read an arbitrary number of years:

vector<Year> ys;

while(true) {

Year y; // get a freshly initialized Year each time around

if (!(ifs>>y))
break;
ys.push_back(y);
}
cout << "read " << ys.size() << " years of readings\n";

for (Year& y : ys)
print_year(ofs,y);

}