#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <iostream>
#include <list>

class Interpreter {
    public:
        // constructor
        Interpreter(std::string data, std::string filename);

        // methods
        void run();
        std::string getostream();

    private:
        // interpreter data
        std::string data;
        std::list<size_t> stack;
        std::list<char> ostream;

        // interpreter states
        bool comment;
        std::string filename;
        int line;
        int column;
        char before_command;

        // methods
        void interpret(char command);

        void push();
        void clone();
        void add();
        void sub();
        void mul();

        void print();
        void input();
};

class Function {
    public:
        // constructor
        Function(std::string name, std::string data);

        // methods
        void run();
    private:
        // function data
        std::string name;
        std::string data;
};

#endif