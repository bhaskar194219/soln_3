// PPPheaders.h

#include<iostream>
#include <sstream>
#include<string>
#include<vector>
#include<span>
#include<stdexcept>
#include<random>

#include<stdint.h>
#include<list>
#include <map>
#include<unordered_map>
#include <set>
#include<memory>
#include <algorithm>

#define PPP_EXPORT
#include "PPP_support.h"

/*
using namespace std; //Commenting this out, so just add std:: when calling library functions
using namespace PPP; //Removing this as well, so just add PPP:: when calling helper functions defined in PPP_support.h
*/

/* disgusting macro hack to get a range checking:

So disgusting infact that we will NOT use them, instead prefer std::vector, and for range checking, instead of s[i], use s.at(i)

#define vector Checked_vector
#define string Checked_string
#define span Checked_span
*/