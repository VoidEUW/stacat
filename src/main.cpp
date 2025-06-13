#include <iostream>

#include "config.h"
#include "main.h"
#include "output.h"
#include "interpreter/interpreter.h"
#include "utils/utils.h"

using namespace std;
using namespace debug;
using namespace error;

int main(int argc, char* argv[]) {
    // check arguments
    program::checkargs(argc, argv);
    // read arguments
    ProgramMode mode = program::readargs(argc, argv);
    // check interpreter mode
    switch (mode) {
        case FILE_INTERPRETER:
            log("Running file interpreter");
            program::run(argv[1]);
            break;
        case CONSOLE_INTERPRETER:
            log("Running console interpreter");
            program::run();
            break;
        case MANUAL:
            log("Displaying manual");
            program::man();
            break;
    }
    exit(EXIT_SUCCESS);
}

namespace program {

    void run(char* filename) {
        // prepare interpreter
        string data = utils::readfile(filename);
        Interpreter interpreter(data, filename);

        // run interpreter
        interpreter.run();

        // get output
        string ostream = interpreter.getostream();
        program::outputconsole(ostream);
    }

    void run() {
        Interpreter interpreter("data", "console");
        interpreter.run();
    }

    void checkargs(int argc, char* argv[]) {
        if (argc < 2) {
            throwError(WRONG_ARGUMENT_COUNT, "Not enough arguments", __LINE__, __FILE__);
        }
        else if (argc > 2) {
            throwError(WRONG_ARGUMENT_COUNT, "Too many arguments", __LINE__, __FILE__);
        }
        return;
    }

    ProgramMode readargs(int argc, char* argv[]) {
        log("Reading arguments");
        return FILE_INTERPRETER;
    }

    void outputconsole(string ostream) {
        cout << ostream << endl;
    }

    void man() {
        log("Displaying manual");
        cout << "Usage: stacat [filename]" << endl;
    }
}