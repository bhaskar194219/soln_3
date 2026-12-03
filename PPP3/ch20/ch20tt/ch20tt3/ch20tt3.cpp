/*
First get the program as written to work and test it with a small file of,
say, a few hundred words. Then try the emphatically not recommended
version that guesses about the size of input and see what happens
when the input buffer b overflows. Note that the worst-case scenario is
that the overflow led to nothing bad in your particular example, so that
you would be tempted to ship it to users.

*/



#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>
#include <random>
#include <chrono>
#include <fstream>
#include <iterator>

using std::string;
using std::vector;
using std::cout;
using std::cin;
using std::default_random_engine;
using std::random_device;
using std::uniform_int_distribution;
using std::pair;
using std::map;
using std::istream;
using std::ofstream;
using std::istream_iterator;
using std::ostream_iterator;
using std::ifstream;

int main()
{
    string from, to;
    cin >> from >> to; // get source and target file names
    ifstream is {from}; // open input stream
    ofstream os {to}; // open output stream
    istream_iterator<string> ii {is}; // make input iterator for stream
    istream_iterator<string> eos; // input sentinel
    ostream_iterator<string> oo {os,"\n"}; // make output iterator for stream
    /*
    //Best method
    vector<string> b {ii,eos}; // b is a vector initialized from inpu
    sort(b.begin(),b.end()); // sort the buffer
    copy(b.begin(),b.end(),oo); // copy buffer to output
    */

    //DONOT use this method, gives Segmentation Fault
    vector<string> b {100}; // don’t guess about the amount of input!
    copy(ii,eos,b.begin());
}