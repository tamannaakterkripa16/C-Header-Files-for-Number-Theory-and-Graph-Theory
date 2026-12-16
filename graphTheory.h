#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/* createGraph: makes a random undirected graph and hands back its edge list.
   Nodes are numbered 0 to N-1. No edge joins a node to itself, and no edge
   shows up twice ((u, v) and (v, u) count as the same edge).
   N is the number of nodes (1 to 100) and E is the number of edges
   (0 to N(N-1)/2).
   Gives back an E-by-2 array where row i holds the two end nodes of edge i.
   It is allocated with malloc, so free each of the E rows first and then the
   array itself. Gives back NULL if the input is invalid or memory runs out. */
int **createGraph(int N, int E);

/* createAdjacencyMatrix: makes a random N-by-N adjacency matrix with exactly
   E distinct edges. Entry [u][v] is 1 if there is an edge from u to v, and 0
   otherwise. There are no self-loops, and an undirected matrix is symmetric.
   N is the number of nodes (1 to 100), E is the number of edges, and Directed
   is 1 for a directed graph or 0 for an undirected one.
   E can go up to N(N-1)/2 for undirected graphs and N(N-1) for directed ones.
   Gives back the matrix (allocated with malloc, so free each of the N rows
   and then the array), or NULL if the input is invalid or memory runs out. */
int **createAdjacencyMatrix(int N, int E, int Directed);

/* printDegree: prints the degree of every node, one line per node, in node
   order. For an undirected graph a line looks like "Node 0: degree = 2". For
   a directed graph it looks like "Node 0: in-degree = 1, out-degree = 2".
   N is the number of nodes (1 to 100), adjMatrix is the N-by-N adjacency
   matrix (you can pass the one from createAdjacencyMatrix straight in), and
   Directed is 0 or 1. It doesn't return anything. If something is wrong with
   the input (bad N, NULL matrix, or Directed not 0 or 1) it prints an error
   message instead. */
void printDegree(int N, int **adjMatrix, int Directed);

#endif
