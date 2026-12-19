#ifndef GRAPHTHEORY_H
#define GRAPHTHEORY_H

// Creates a random undirected graph as an E x 2 edge list.
// Limits: 1 <= N <= 100, 0 <= E <= N(N-1)/2.
// Returns a dynamically allocated array or NULL on failure.
int **createGraph(int N, int E);

// Creates an N x N adjacency matrix.
// Directed: 0 = undirected, 1 = directed.
// Limits: 1 <= N <= 100.
// E must be between 0 and N(N-1)/2 or N(N-1),
// depending on the graph type.
// Returns a dynamically allocated matrix or NULL on failure.
int **createAdjacencyMatrix(int N, int E, int Directed);

// Prints the degree of every node in the adjacency matrix.
// Limits: 1 <= N <= 100, Directed must be 0 or 1.
// Returns nothing. Prints an error for invalid input.
void printDegree(int N, int **adjMatrix, int Directed);

#endif