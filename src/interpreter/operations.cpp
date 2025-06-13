#include <iostream>

#include "interpreter.h"
#include "../output.h"

using namespace std;
using namespace debug;
using namespace error;

void Interpreter::push() {
    this->stack.push_back(1);
    this->column++;
}

void Interpreter::clone() {
    this->stack.push_back(this->stack.back());
    this->column++;
}

void Interpreter::add() {
    long long value = this->stack.back();
    this->stack.pop_back();
    this->stack.back() += value;
}

void Interpreter::sub() {
    long long value = this->stack.back();
    this->stack.pop_back();
    this->stack.back() -= value;
}

void Interpreter::mul() {
    long long value = this->stack.back();
    this->stack.pop_back();
    this->stack.back() *= value;
}

void Interpreter::print() {
    this->ostream.push_back(this->stack.back());
    this->stack.pop_back();
    this->column++;
}

void Interpreter::input() {
    log("Inputting");
}