#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "logic.h"
#include "storage.h"
#include "qm.h"

/* Show main menu */
static void showMenu(void)
{
    printf("\n===== LogicLab =====\n");
    printf("1. Logic gates\n");
    printf("2. Half adder\n");
    printf("3. Full adder\n");
    printf("4. Truth table\n");
    printf("5. Load last result\n");
    printf("6. 4-bit adder\n");
    printf("7. QM Boolean simplifier\n");
    printf("0. Exit\n");
    printf("Select: ");
}

/* Read and check binary inputs */
static int readAB(int* a, int* b)
{
    printf("Enter A and B (0 or 1): ");
    if (scanf("%d %d", a, b) != 2)
        return 0;

    return (*a == 0 || *a == 1) &&
        (*b == 0 || *b == 1);
}

/* Logic gates */
static void runGates(void)
{
    int a, b;
    if (!readAB(&a, &b))
    {
        printf("Invalid input!\n");
        return;
    }

    printf("AND  = %d\n", a & b);
    printf("OR   = %d\n", a | b);
    printf("XOR  = %d\n", a ^ b);
    printf("NAND = %d\n", !(a & b));
    printf("NOR  = %d\n", !(a | b));
    printf("XNOR = %d\n", !(a ^ b));
    printf("NOT A = %d\nNOT B = %d\n", !a, !b);
    printf("\nA B | AND OR XOR NAND NOR XNOR\n");
    for (int x = 0; x <= 1; x++)
    {
        for (int y = 0; y <= 1; y++)
        {
            printf("%d %d |  %d   %d   %d    %d   %d   %d\n",
                x, y, x & y, x | y, x ^ y,
                !(x & y), !(x | y), !(x ^ y));
        }
    }
}

/* Half adder and full adder */
static void runAdder(int inputs)
{
    int a, b, cin = 0, sum, carry;
    if (!readAB(&a, &b))
    {
        printf("Invalid input!\n");
        return;
    }

    if (inputs == 2)
        halfAdder(a, b, &sum, &carry);
    else
    {
        printf("Enter Cin (0 or 1): ");
        if (scanf("%d", &cin) != 1 ||
            (cin != 0 && cin != 1))
        {
            printf("Invalid input!\n");
            return;
        }
        fullAdder(a, b, cin, &sum, &carry);
    }

    printf("SUM = %d, CARRY = %d\n", sum, carry);
    saveResult(inputs, a, b, cin, sum, carry);
}

/* Generate truth table */
static void runTruthTable(void)
{
    int inputs;
    printf("Half adder (2) or Full adder (3): ");
    if (scanf("%d", &inputs) == 1 &&
        (inputs == 2 || inputs == 3))
        printTruthTable(inputs);
    else
        printf("Invalid input!\n");
}

/* Four-bit addition */
static void runFourBit(void)
{
    int x, y;
    printf("Enter two numbers (0-15): ");
    if (scanf("%d %d", &x, &y) == 2 &&
        x >= 0 && x <= 15 && y >= 0 && y <= 15)
        fourBitAdder(x, y);
    else
        printf("Invalid input!\n");
}

/* Main program */
int main(void)
{
    int choice;

    while (1)
    {
        showMenu();
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice)
        {
        case 1:
            runGates();
            break;
        case 2:
            runAdder(2);
            break;
        case 3:
            runAdder(3);
            break;
        case 4:
            runTruthTable();
            break;
        case 5:
            loadResult();
            break;
        case 6:
            runFourBit();
            break;
        case 7:
            runQM();
            break;
        case 0:
            printf("Goodbye!\n");
            return 0;
        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}