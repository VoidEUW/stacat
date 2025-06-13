#include <iostream>

#include "config.h"
#include "output.h"

using namespace std;

namespace debug {

    void log(string message) {
        if (DEBUG) {
            cerr << "(\033[1;33mDEBUG\033[0m)\033[1;34mLOG\033[0m: " << message << endl;
        }
    }

    void log(string message, int line) {
        if (DEBUG) {
            cerr << "(\033[1;33mDEBUG\033[0m)\033[1;34mLOG\033[0m: " << message << " at line " << line << endl;
        }
    }

    void log(string message, int line, int column, int codeLine) {
        if (DEBUG) {
            cerr << "(\033[1;33mDEBUG\033[0m)\033[1;34mLOG\033[0m: " << message << " at line " << line << " at column " << column << " at code line " << codeLine << endl;
        }
    }
}

namespace error {

    void throwError(RuntimeError error, const string message, int line, const string file) {
        string errorMessage = getRuntimeError(error);
        if (DEBUG) {
            cerr << "(\033[1;33mDEBUG\033[0m)\033[1;31mERROR\033[0m: " << errorMessage << " at file '" << file << "' at line " << line << endl;
        }
        else {
            cerr << "\033[1;31mERROR\033[0m: " << errorMessage << endl;
        }
    }

    string getRuntimeError(RuntimeError error) {
        switch (error) {
            case WRONG_ARGUMENT_COUNT:
                return "Wrong argument count";
            case WRONG_FILE_EXTENSION:
                return "Wrong file extension";
            case FILE_NOT_FOUND:
                return "File not found";
            case FILE_READ_ERROR:
                return "File read error";
            case FILE_EMPTY_ERROR:
                return "File empty error";
        }
    }

    void throwError(InterpreterError error, const string file, const int line, const int column, const char instruction, const int codeline, const string sourcefile) {
        string errorMessage = getInterpreterError(error);
        if (DEBUG) {
            cerr << "\033[1;35m" << file << ":l" << line << ":c" << column << "\033[0m\033[1;35m '" << instruction << "':\033[0m \033[1;31mERROR\033[0m " << "I DOAN UNDERSTAND DIS! (at line " << codeline << " at file '" << sourcefile << "')" << endl;
        }
        else {
            cerr << "\033[1;35m" << file << ":l" << line << ":c" << column << "\033[0m\033[1;35m '" << instruction << "':\033[0m \033[1;31mERROR\033[0m " << "I DOAN UNDERSTAND DIS! " << endl;
        }
    }

    string getInterpreterError(InterpreterError error) {
        switch (error) {
            case UNKNOWN_INSTRUCTION:
                return "Unknown instruction";
            case POINTER_OUT_OF_BOUNDS:
                return "Pointer out of bounds";
            case INVALID_VALUE:
                return "Invalid value";
        }
    }   
}