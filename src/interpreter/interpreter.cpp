#include <iostream>

#include "interpreter.h"
#include "../output.h"

using namespace std;
using namespace debug;
using namespace error;

Interpreter::Interpreter(string data, string filename) {
    // interpreter data
    this->data = data;
    this->stack = list<size_t>();
    this->ostream = list<char>();

    // interpreter states
    this->comment = false;
    this->filename = filename;
    this->line = 1;
    this->column = 1;
    this->before_command = 0;
}

void Interpreter::run() {
    // run interpreter
    for (char command : this->data) {
        this->interpret(command);
    }
    this->ostream.reverse();

    // clear stack
    this->stack.clear();
}

void Interpreter::interpret(char command) {
    // evaluate command
    switch (command) {
        case '>':
            this->push();
            break;
        case '^':
            this->clone();
            break;
        case '+':
            this->add();
            break;
        case '-':
            this->sub();
            break;
        case '*':
            this->mul();
            break;
        case '!':
            if (!this->comment) {
                this->print();
            }
            break;
        case '?':
            this->input();
            break;
        case ' ':
            break;
        case '\n':
            this->line++;
            this->column = 1;
            this->comment = false;
            break;
        case '\t':
            this->column += 4;
            break;
        case '_':
            this->comment = !this->comment;
            break;
        default:
            if (!this->comment) {
                throwError(UNKNOWN_INSTRUCTION, this->filename, this->line, this->column, command, __LINE__, __FILE__);
                exit(EXIT_FAILURE);
            }
            break;
    }
}

string Interpreter::getostream() {
    string output = "";
    for (char c : this->ostream) {
        output += c;
    }
    return output;
}