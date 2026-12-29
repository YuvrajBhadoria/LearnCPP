#pragma once
#include <unordered_map>

using Operation = int(*)(int, int);

int ADD(int a, int b);
int SUB(int a, int b);
int MUL(int a, int b);
int DIV(int a, int b);
int AND(int a, int b);
int OR(int a, int b);
int XOR(int a, int b);
int calculate(Operation op, int a, int b);
void EXIT();

extern std::unordered_map<std::string, Operation> operations;
