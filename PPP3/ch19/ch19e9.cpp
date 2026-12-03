/*
Define a program that counts the number of words in a Document.
Provide two versions: one that defines word as “a whitespaceseparated
sequence of characters” and one that defines word as “a
sequence of consecutive alphabetic characters.” For example, with
the former definition, alpha.numeric and as12b are both single words,
whereas with the second definition they are both two words.

*/



#include <iostream>
#include <iterator>
#include <vector>
#include <string>
#include <stdexcept>
#include <list>
#include <fstream>
#include <span>
#include <cctype>
#include <algorithm>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

using Line = std::vector<char>; // a line is a vector of characters

class Text_iterator { // keep track of line and character position within a document
private:
    std::list<Line>::iterator ln;
    Line::iterator pos;
    
public:
    Text_iterator(std::list<Line>::iterator ll, Line::iterator pp)
    // line ll’s character position pp
    :ln{ll}, pos{pp} { }

    //  Adding these getter fns 
    std::list<Line>::iterator get_line() { return ln; }
    Line::iterator& get_pos() { return pos; }
    
    
    //Adding all this, so std::find() will accept Text_iterator 
    using iterator_category = std::forward_iterator_tag;
    using value_type        = char;
    using difference_type   = std::ptrdiff_t;
    using pointer           = char*;
    using reference         = char&;

    char& operator*() { return *pos; }

    Text_iterator& operator++();

    bool operator==(const Text_iterator& other) const
        { return ln==other.ln && pos==other.pos; }
    bool operator!=(const Text_iterator& other) const
        { return !(*this==other); }
    };


    Text_iterator& Text_iterator::operator++()
    {
        ++pos; // proceed to next character
        if (pos==ln->end()) {
        ++ln; // proceed to next line
        pos = ln->begin(); // bad if ln==line.end(); so make sure it isn’t
    }
    
    return *this;
}

    Text_iterator operator+ (Text_iterator a, int z) {
        a.get_pos() += z;
        return a;
    }


struct Document {
    std::list<Line> line;
    Document() { line.push_back(Line{}); }   

    Text_iterator begin() // first character of first line
        { return Text_iterator{line.begin(), line.begin()->begin()}; }

    Text_iterator end() // one beyond the last character of the last line
    {
        auto last = line.end();
        --last; // we know that the document is not empty
        return Text_iterator{last, (*last).end()};
    }
};

std::istream& operator>>(std::istream& is, Document& d)
{
    for (char ch; is.get(ch); ) {
        d.line.back().push_back(ch); // add the character
        if (ch=='\n') {
        d.line.push_back(Line{});// add another line
        
        }
    }
    if (d.line.back().size())
        d.line.push_back(Line{}); // add final empty line (it will be equivalent to 1 ' ' char ig)
    return is;
}

void erase_line(Document& d, int n)
{
    if (!(0<=n && n<d.line.size()))
        return;
    auto p = d.line.begin();
    std::advance(p,n);
    d.line.erase(p); //No need to put std:: here since it is a member function
}

int position = -1;

bool match (Text_iterator first, Text_iterator last, std::string s) {
    int i = 0;
    for(auto p = first;  p != last && i != s.size() ; ++p, i++) { //We have defined ++p, not p++
        if (*p != s[i]) return false;
        }

    if (i != s.size())
        return false;
    position = i;
    return true;
}

Text_iterator find_replace(Document& d, const std::string& s, const std::string& replace_value)
// find s in [first:last)
/*
    Now we have access to our vector
*/
{   Text_iterator first = d.begin();
    Text_iterator last = d.end();
    if (s.size()==0) // can’t find an empty string
        return last;

    char first_char = s[0];
    auto p = last;
    
    int found_count = 0;

    bool found = match(p,last,s);
    
    int curr_line = 0;
    for (p = std::find(first,last,first_char); !(p == last) ;) {
        found = false;
        for (p = std::find(p,last,first_char); !(p ==last || found); ) 
            {   
                found = (match(p,last,s));
                if (!found) {
                    ++p; // Only advance if it wasn't a match
                    continue;
                }
            }

            
        
        if (found) found_count++;
        
        if (found) {
            size_t len_original = s.size(), len_rep = replace_value.size();
            //Erase the original, then insert in its place

            auto line_it = p.get_line();
            auto start_pos = p.get_pos(); //on the vector
            auto end_pos = start_pos + len_original;

            auto current_pos = (*line_it).erase(start_pos, end_pos);

            for (int i = 0; i < len_rep; ++i, ++current_pos ) {
                current_pos = (*line_it).insert(current_pos, replace_value[i]);

            }

            p = Text_iterator(line_it, current_pos);
        
                }
    }
    return p;
}

size_t doc_char_count (Document& d) {
    size_t i = 0;
    for (auto p: d) {
        i++;
    }
    return i;
}

size_t doc_word_ws (Document& d) {
    size_t word_count = 0;

    for (Text_iterator p = d.begin(); p != d.end(); ) {
        char current_char = *p;
        if (isspace(current_char)) {
            ++p;
            continue;
        }
        if (!(isspace(current_char))) word_count++;
        for ( ; p != d.end()  && !(isspace(*p)) ; ++p ){ //Now move ahead until it encounters whitespace
            //do nothing
        }

        
    }

    return word_count;
}

size_t doc_word_alp (Document& d) {
    size_t word_count = 0;

    for (Text_iterator p = d.begin(); p != d.end(); ) {
        char current_char = *p;
        if (!isalpha(current_char)) {
            ++p;
            continue;
        }
        if (isalpha(current_char)) word_count++;
        for ( ; p != d.end() && (isalpha(*p)); ++p ) {
            //do nothing
        }
    }

    return word_count;
}

int main () {

    return 0;
}