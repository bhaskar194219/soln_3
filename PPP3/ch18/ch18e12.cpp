/*
Define a File_handle class with a constructor that takes a string
argument (the file name), opens the file in the constructor and
closes it in the destructor.

*/

#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>

using std::string;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

class File_handle {
private:
    string file_name;
    std::ifstream file; //yes, we can put it here, so it won't easily go out of scope


public:
    File_handle(const string& f_name): file_name{f_name} {
        file.open(f_name);
        if (!file.is_open()) error("Could not open file\n");
    }

    ~File_handle() {
        file.close();
    }

};