#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2022-2-60-037"

// Displays expected and actual results
 void showResult(const char *test, long long expected,
                long long actual)
{
    printf("%s\n", test);

    printf("Expected: %" PRId64 " | Actual: %" PRId64 " | %s\n\n",
           (int64_t)expected, (int64_t)actual,
           expected == actual ? "PASS" : "FAIL");
}

// GCD test cases
void testGCD(void)
{
    showResult("GCD(48, 18)", 6, GCD(48, 18));

    showResult("GCD(0, 25)", 25, GCD(0, 25));

    showResult("GCD(999999999999999999, 999999999999999998)",
               1, GCD(999999999999999999LL,
                      999999999999999998LL));

    showResult("GCD(0, 0)", 0, GCD(0, 0));
}

// Prime number test cases
void testPrime(void)
{
    showResult("isPrime(1)", 0, isPrime(1));

    showResult("isPrime(17)", 1, isPrime(17));

    showResult("isPrime(18)", 0, isPrime(18));

    showResult("isPrime(999999999989)",
               1, isPrime(999999999989LL));
}

// Permutation test cases
void testNPr(void)
{
    showResult("nPr(5, 0)", 1, nPr(5, 0));

    showResult("nPr(5, 3)", 60, nPr(5, 3));

    showResult("nPr(20, 20)",
               2432902008176640000LL, nPr(20, 20));

    showResult("nPr(21, 2)", -1, nPr(21, 2));

    showResult("nPr(3, 5)", 0, nPr(3, 5));
}

// Combination test cases
void testNCr(void)
{
    showResult("nCr(5, 0)", 1, nCr(5, 0));

    showResult("nCr(5, 2)", 10, nCr(5, 2));

    showResult("nCr(60, 30)",
               118264581564861424LL, nCr(60, 30));

    showResult("nCr(61, 2)", -1, nCr(61, 2));

    showResult("nCr(3, 5)", 0, nCr(3, 5));
}

// Releases dynamically allocated memory
void releaseArray(int **array, int rows)
{
    if (array == NULL)
        return;

    for (int i = 0; i < rows; i++)
        free(array[i]);

    free(array);
}

// Edge list test
void testGraph(void)
{
    int N = 5, E = 4;
    int **edges = createGraph(N, E);

    if (edges == NULL)
    {
        printf("Graph creation failed.\n");
        return;
    }

    printf("Edge List (N = 5, E = 4):\n");

    bool seen[5][5] = {false};
    bool valid = true;

    for (int i = 0; i < E; i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        printf("Edge %d: (%d, %d)\n", i + 1, u, v);

        if (u < 0 || u >= N || v < 0 || v >= N ||
            u == v)
        {
            valid = false;
        }
        else if (seen[u][v])
        {
            valid = false;
        }
        else
        {
            seen[u][v] = true;
            seen[v][u] = true;
        }
    }

    printf("\nExpected: 4 distinct edges, no self-loops\n");
    printf("Result: %s\n", valid ? "PASS" : "FAIL");

    releaseArray(edges, E);
}

// Adjacency matrix and degree test
void testMatrix(int Directed)
{
    int N = 5, E = 6;

    int **matrix = createAdjacencyMatrix(N, E, Directed);

    if (matrix == NULL)
    {
        printf("Matrix creation failed.\n");
        return;
    }

    printf("%s Adjacency Matrix (N = 5, E = 6):\n",
           Directed ? "Directed" : "Undirected");

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%d ", matrix[i][j]);

        printf("\n");
    }

    printf("\nNode Degrees:\n");
    printDegree(N, matrix, Directed);

    int inSum = 0, outSum = 0;

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            outSum += matrix[i][j];
            inSum += matrix[j][i];
        }
    }

    printf("\nHandshaking Lemma Check:\n");

    if (Directed == 0)
    {
        showResult("Sum of degrees (2E)",
                   2 * E, outSum);
    }
    else
    {
        showResult("Sum of in-degrees (E)",
                   E, inSum);

        showResult("Sum of out-degrees (E)",
                   E, outSum);
    }

    releaseArray(matrix, N);
}

// Invalid graph input tests
void testInvalid(void)
{
    int **edges = createGraph(5, 11);

    printf("createGraph(5, 11)\n");
    printf("Expected: NULL | Actual: %s\n\n",
           edges == NULL ? "NULL (PASS)" : "NOT NULL (FAIL)");

    releaseArray(edges, 11);

    int **matrix = createAdjacencyMatrix(5, 11, 0);

    printf("createAdjacencyMatrix(5, 11, 0)\n");
    printf("Expected: NULL | Actual: %s\n\n",
           matrix == NULL ? "NULL (PASS)" : "NOT NULL (FAIL)");

    releaseArray(matrix, 5);

    printf("printDegree with NULL matrix:\n");
    printf("Expected: Error message\n");
    printDegree(5, NULL, 0);
}

// Main test program
int main(int argc, char *argv[])
{
    srand((unsigned int)time(NULL));

    printf("Student ID: %s\n", STUDENT_ID);
    printf("CSE106 Library Testing\n\n");

    if (argc == 1)
    {
        testGCD();
        testPrime();
        testNPr();
        testNCr();
        testGraph();

        testMatrix(0);
        testMatrix(0);

        testMatrix(1);
        testMatrix(1);

        testInvalid();
    }
    else if (strcmp(argv[1], "gcd") == 0)
        testGCD();
    else if (strcmp(argv[1], "prime") == 0)
        testPrime();
    else if (strcmp(argv[1], "npr") == 0)
        testNPr();
    else if (strcmp(argv[1], "ncr") == 0)
        testNCr();
    else if (strcmp(argv[1], "edges") == 0)
        testGraph();
    else if (strcmp(argv[1], "undirected") == 0)
        testMatrix(0);
    else if (strcmp(argv[1], "directed") == 0)
        testMatrix(1);
    else if (strcmp(argv[1], "invalid") == 0)
        testInvalid();
    else
        printf("Invalid test name.\n");

    return 0;
}