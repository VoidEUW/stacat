#ifndef MAIN_H
#define MAIN_H

#include "config.h"

int main(int argc, char* argv[]);

typedef enum ProgramMode {
    FILE_INTERPRETER,
    CONSOLE_INTERPRETER,
    MANUAL
} ProgramMode;

namespace program {
    // main.cpp
    void run(char* filename);
    void run();
    void checkargs(int argc, char* argv[]);
    ProgramMode readargs(int argc, char* argv[]);
    void outputconsole(std::string ostream);

    void man();
}

#endif