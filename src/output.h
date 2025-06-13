#ifndef ERROR_H
#define ERROR_H

typedef enum RuntimeError {
    WRONG_ARGUMENT_COUNT,
    WRONG_FILE_EXTENSION,
    FILE_NOT_FOUND,
    FILE_READ_ERROR,
    FILE_EMPTY_ERROR
} RuntimeError;

typedef enum InterpreterError {
    UNKNOWN_INSTRUCTION,
    POINTER_OUT_OF_BOUNDS,
    INVALID_VALUE
} InterpreterError;

namespace debug {
    void log(std::string message);
    void log(std::string message, int line);
    void log(std::string message, int line, int column, int codeLine);
}

namespace error {
    void throwError(RuntimeError error, const std::string message, int line, const std::string file);
    std::string getRuntimeError(RuntimeError error);
    void throwError(InterpreterError error, const std::string file, const int line, const int column, const char instruction, const int codeline, const std::string sourcefile);
    std::string getInterpreterError(InterpreterError error);
}

#endif