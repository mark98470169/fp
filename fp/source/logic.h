#ifndef LOGIC_H
#define LOGIC_H

void halfAdder(int a, int b, int* sum, int* carry);
void fullAdder(int a, int b, int cin, int* sum, int* carry);
void printTruthTable(int inputs);
void fourBitAdder(int a, int b);
#endif