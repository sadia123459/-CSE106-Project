#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>

// Allocates a dynamic 2D array
static int **allocate2D(int rows, int cols)
{
    int **array = malloc((rows > 0 ? rows : 1)
                         * sizeof(int *));

    if (array == NULL)
        return NULL;

    for (int i = 0; i < rows; i++)
    {
        array[i] = calloc(cols, sizeof(int));

        if (array[i] == NULL)
        {
            for (int j = 0; j < i; j++)
                free(array[j]);

            free(array);
            return NULL;
        }
    }

    return array;
}

// Frees a dynamic 2D array
static void free2D(int **array, int rows)
{
    for (int i = 0; i < rows; i++)
        free(array[i]);

    free(array);
}

// Generates distinct random edges
static int **randomEdges(int N, int E, int Directed)
{
    int pool[9900][2];
    int count = 0;

    // Create a pool of all possible valid edges
    for (int u = 0; u < N; u++)
    {
        for (int v = 0; v < N; v++)
        {
            if (u != v && (Directed == 1 || u < v))
            {
                pool[count][0] = u;
                pool[count][1] = v;
                count++;
            }
        }
    }

    int **edges = allocate2D(E, 2);

    if (edges == NULL)
        return NULL;

    // Randomly select edges without repetition
    for (int i = 0; i < E; i++)
    {
        int index = rand() % count;

        edges[i][0] = pool[index][0];
        edges[i][1] = pool[index][1];

        // Remove the selected edge from the pool
        pool[index][0] = pool[count - 1][0];
        pool[index][1] = pool[count - 1][1];
        count--;
    }

    return edges;
}

// Creates an undirected graph as an edge list
int **createGraph(int N, int E)
{
    if (N < 1 || N > 100 || E < 0)
        return NULL;

    if (E > N * (N - 1) / 2)
        return NULL;

    return randomEdges(N, E, 0);
}

// Creates a directed or undirected adjacency matrix
int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (N < 1 || N > 100 || E < 0)
        return NULL;

    if (Directed != 0 && Directed != 1)
        return NULL;

    int maxEdges;

    if (Directed == 1)
        maxEdges = N * (N - 1);
    else
        maxEdges = N * (N - 1) / 2;

    if (E > maxEdges)
        return NULL;

    int **matrix = allocate2D(N, N);

    if (matrix == NULL)
        return NULL;

    int **edges = randomEdges(N, E, Directed);

    if (edges == NULL)
    {
        free2D(matrix, N);
        return NULL;
    }

    for (int i = 0; i < E; i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        matrix[u][v] = 1;

        if (Directed == 0)
            matrix[v][u] = 1;
    }

    free2D(edges, E);

    return matrix;
}

// Prints the degree of every node
void printDegree(int N, int **adjMatrix, int Directed)
{
    if (N < 1 || N > 100 || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1))
    {
        printf("Error: Invalid graph input.\n");
        return;
    }

    for (int i = 0; i < N; i++)
    {
        if (adjMatrix[i] == NULL)
        {
            printf("Error: Invalid adjacency matrix.\n");
            return;
        }
    }

    // Validate adjacency matrix
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if ((adjMatrix[i][j] != 0 &&
                 adjMatrix[i][j] != 1) ||
                (i == j && adjMatrix[i][j] != 0) ||
                (Directed == 0 &&
                 adjMatrix[i][j] != adjMatrix[j][i]))
            {
                printf("Error: Invalid adjacency matrix.\n");
                return;
            }
        }
    }

    for (int i = 0; i < N; i++)
    {
        int inDegree = 0;
        int outDegree = 0;

        for (int j = 0; j < N; j++)
        {
            outDegree += adjMatrix[i][j];
            inDegree += adjMatrix[j][i];
        }

        if (Directed == 0)
        {
            printf("Node %d: degree = %d\n",
                   i, outDegree);
        }
        else
        {
            printf("Node %d: in-degree = %d, out-degree = %d\n",
                   i, inDegree, outDegree);
        }
    }
}