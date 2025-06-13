#ifndef UTILS_H
#define UTILS_H

#include <fstream>

namespace utils {
    // readfile.cpp
    std::string readfile(const char* filename);
    bool checkfile(std::ifstream& file);
}

#endif