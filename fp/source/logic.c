#include "logic.h"
#include <stdio.h>
#include <math.h>

void halfAdder(int a, int b, int* sum, int* carry)
{
    *sum = a ^ b;
    *carry = a & b;
}

void fullAdder(int a, int b, int cin, int* sum, int* carry)
{
    *sum = a ^ b ^ cin;
    *carry = (a & b) | ((a ^ b) & cin);
}

void printTruthTable(int inputs)
{
    int rows = (int)pow(2, inputs);
    int a, b, cin, sum, carry;

    if (inputs == 2)
        printf("A B | SUM CARRY\n");
    else
        printf("A B Cin | SUM CARRY\n");

    for (int i = 0; i < rows; i++)
    {
        if (inputs == 2)
        {
            a = (i >> 1) & 1;
            b = i & 1;
            halfAdder(a, b, &sum, &carry);
            printf("%d %d |  %d    %d\n", a, b, sum, carry);
        }
        else
        {
            a = (i >> 2) & 1;
            b = (i >> 1) & 1;
            cin = i & 1;
            fullAdder(a, b, cin, &sum, &carry);
            printf("%d %d  %d  |  %d    %d\n", a, b, cin, sum, carry);
        }
    }
}
void fourBitAdder(int a, int b)
{
    int result[4];
    int carry = 0;
    int sum, nextCarry;

    printf("Bit | A B Cin | SUM Cout\n");
    for (int i = 0; i < 4; i++)
    {
        int x = (a >> i) & 1;
        int y = (b >> i) & 1;
        fullAdder(x, y, carry, &sum, &nextCarry);
        result[i] = sum;
        printf(" %d  | %d %d  %d  |  %d    %d\n",
            i, x, y, carry, sum, nextCarry);
        carry = nextCarry;
    }

    printf("Binary result: %d", carry);
    for (int i = 3; i >= 0; i--)
        printf("%d", result[i]);
    printf("\nDecimal result: %d\n", a + b);
}