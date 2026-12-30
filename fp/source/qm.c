#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "qm.h"

#define MAX 6561
#define MINTERMS 256

typedef struct
{
    int bits, dash, used;
} Term;

static Term current[MAX], next[MAX], prime[MAX];
static unsigned char cover[MAX][MINTERMS];
static int literals[MAX], chosen[MAX], best[MAX];
static int hits[MINTERMS], candidates[MINTERMS];
static int mins[MINTERMS];
static int p, mCount, bestCount, bestCost, stopped;
static long nodes;
static clock_t start;

static int ones(int x)
{
    int count = 0;
    while (x)
    {
        count += x & 1;
        x >>= 1;
    }
    return count;
}

static void addTerm(Term t[], int* count, int bits, int dash)
{
    bits &= ~dash;
    for (int i = 0; i < *count; i++)
        if (t[i].bits == bits && t[i].dash == dash)
            return;
    t[*count].bits = bits;
    t[*count].dash = dash;
    t[*count].used = 0;
    (*count)++;
}

static void printTerm(Term t, int n)
{
    for (int i = n - 1; i >= 0; i--)
    {
        if (t.dash & (1 << i))
            printf("-");
        else
            printf("%d", (t.bits >> i) & 1);
    }
}

static void printExpression(Term t, int n)
{
    int printed = 0;
    for (int i = n - 1; i >= 0; i--)
    {
        if (t.dash & (1 << i))
            continue;
        printf("%c", 'A' + n - 1 - i);
        if (!(t.bits & (1 << i)))
            printf("'");
        printed = 1;
    }
    if (!printed)
        printf("1");
}

/* Select a prime implicant and count newly covered minterms. */
static int selectTerm(int i)
{
    int gain = 0;
    chosen[i] = 1;
    for (int j = 0; j < mCount; j++)
        if (cover[i][j] && hits[j]++ == 0)
            gain++;
    return gain;
}

static void unselectTerm(int i)
{
    chosen[i] = 0;
    for (int j = 0; j < mCount; j++)
        if (cover[i][j])
            hits[j]--;
}

/* Greedy cover provides a valid solution first. */
static void greedyCover(void)
{
    int remaining = mCount;
    bestCount = 0;
    bestCost = 0;
    while (remaining > 0)
    {
        int pick = -1, maxGain = 0;
        for (int i = 0; i < p; i++)
        {
            int gain = 0;
            if (chosen[i])
                continue;
            for (int j = 0; j < mCount; j++)
                if (cover[i][j] && !hits[j])
                    gain++;
            if (gain > maxGain ||
                (gain == maxGain && gain > 0 &&
                    literals[i] < literals[pick]))
            {
                maxGain = gain;
                pick = i;
            }
        }
        if (pick < 0)
            break;
        remaining -= selectTerm(pick);
        bestCount++;
        bestCost += literals[pick];
    }
    memcpy(best, chosen, sizeof(best));
    memset(chosen, 0, sizeof(chosen));
    memset(hits, 0, sizeof(hits));
}

/* Recursive search: minimize terms, then literals. */
static void searchCover(int remaining, int count, int cost)
{
    if (remaining == 0)
    {
        if (count < bestCount ||
            (count == bestCount && cost < bestCost))
        {
            bestCount = count;
            bestCost = cost;
            memcpy(best, chosen, sizeof(best));
        }
        return;
    }
    if (count >= bestCount || stopped)
        return;

    if (++nodes > 200000 ||
        clock() - start > 3 * CLOCKS_PER_SEC)
    {
        stopped = 1;
        return;
    }

    int col = -1;
    for (int j = 0; j < mCount; j++)
        if (!hits[j] &&
            (col < 0 || candidates[j] < candidates[col]))
            col = j;

    for (int i = 0; i < p && !stopped; i++)
    {
        if (!chosen[i] && cover[i][col])
        {
            int gain = selectTerm(i);
            searchCover(remaining - gain, count + 1,
                cost + literals[i]);
            unselectTerm(i);
        }
    }
}

void runQM(void)
{
    int n, total, m, count = 0, round = 1;
    int present[MINTERMS] = { 0 };
    p = 0;
    mCount = 0;

    printf("Number of variables (2-8): ");
    if (scanf("%d", &n) != 1 || n < 2 || n > 8)
        return;
    printf("Number of minterms: ");
    if (scanf("%d", &total) != 1 ||
        total < 0 || total >(1 << n))
        return;
    if (total > 0)
        printf("Enter minterms: ");

    for (int i = 0; i < total; i++)
    {
        if (scanf("%d", &m) != 1 || m < 0 || m >= (1 << n))
        {
            printf("Invalid minterm!\n");
            return;
        }
        present[m] = 1;
    }
    for (int i = 0; i < (1 << n); i++)
        if (present[i])
        {
            mins[mCount++] = i;
            addTerm(current, &count, i, 0);
        }
    if (mCount == 0)
    {
        printf("F = 0\n");
        return;
    }

    while (count > 0)
    {
        int nextCount = 0;
        printf("\nRound %d:\n", round++);
        for (int g = 0; g <= n; g++)
            for (int i = 0; i < count; i++)
                if (ones(current[i].bits) == g)
                {
                    printf("Group %d: ", g);
                    printTerm(current[i], n);
                    printf("\n");
                }

        for (int i = 0; i < count; i++)
            for (int j = i + 1; j < count; j++)
            {
                int diff = current[i].bits ^ current[j].bits;
                if (current[i].dash == current[j].dash &&
                    ones(diff) == 1)
                {
                    current[i].used = 1;
                    current[j].used = 1;
                    addTerm(next, &nextCount, current[i].bits,
                        current[i].dash | diff);
                }
            }
        for (int i = 0; i < count; i++)
            if (!current[i].used)
                addTerm(prime, &p, current[i].bits, current[i].dash);

        count = nextCount;
        for (int i = 0; i < count; i++)
            current[i] = next[i];
    }

    memset(candidates, 0, sizeof(candidates));
    memset(chosen, 0, sizeof(chosen));
    memset(hits, 0, sizeof(hits));
    for (int i = 0; i < p; i++)
    {
        literals[i] = n - ones(prime[i].dash);
        for (int j = 0; j < mCount; j++)
        {
            cover[i][j] =
                ((mins[j] & ~prime[i].dash) == prime[i].bits);
            if (cover[i][j])
                candidates[j]++;
        }
    }

    greedyCover();
    nodes = 0;
    stopped = 0;
    start = clock();
    searchCover(mCount, 0, 0);

    printf("\nPrime implicants (* = selected):\n");
    for (int i = 0; i < p; i++)
    {
        printf("%c ", best[i] ? '*' : ' ');
        printTerm(prime[i], n);
        printf(" : ");
        for (int j = 0; j < mCount; j++)
            if (cover[i][j])
                printf("%d ", mins[j]);
        printf("\n");
    }

    printf(stopped ? "\nBest found (limit reached):\n" :
        "\nMinimum SOP:\n");
    printf("F = ");
    int first = 1;
    for (int i = 0; i < p; i++)
        if (best[i])
        {
            if (!first)
                printf(" + ");
            printExpression(prime[i], n);
            first = 0;
        }
    printf("\n");
    int mismatches = 0;
    for (int k = 0; k < (1 << n); k++)
    {
        int output = 0;
        for (int i = 0; i < p; i++)
        {
            if (best[i] &&
                ((k & ~prime[i].dash) == prime[i].bits))
                output = 1;
        }
        if (output != present[k])
            mismatches++;
    }

    printf("Terms: %d\n", bestCount);
    printf("Literals: %d\n", bestCost);
    printf("Verification: %s\n",
        mismatches == 0 ? "PASS" : "FAIL");
}