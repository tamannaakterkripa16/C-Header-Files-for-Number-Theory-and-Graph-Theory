#include "graphTheory.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void seedRandomOnce(void)
{
    static int seeded = 0;

    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
}

static int **allocateMatrix(int rows, int columns)
{
    int **matrix;
    int i;

    matrix = (int **)malloc((size_t)rows * sizeof(int *));
    if (matrix == NULL) {
        return NULL;
    }

    for (i = 0; i < rows; ++i) {
        matrix[i] = (int *)calloc((size_t)columns, sizeof(int));
        if (matrix[i] == NULL) {
            int j;
            for (j = 0; j < i; ++j) {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }

    return matrix;
}


static void shufflePairs(int pairs[][2], int count)
{
    int i;

    for (i = count - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int temp0 = pairs[i][0];
        int temp1 = pairs[i][1];

        pairs[i][0] = pairs[j][0];
        pairs[i][1] = pairs[j][1];
        pairs[j][0] = temp0;
        pairs[j][1] = temp1;
    }
}

int **createGraph(int N, int E)
{
    int total;
    int pairs[4950][2];
    int **edgeList;
    int u, v, k = 0, i;

    if (N < 1 || N > 100 || E < 0) {
        return NULL;
    }

    total = N * (N - 1) / 2;
    if (E > total) {
        return NULL;
    }

    edgeList = (int **)malloc((size_t)(E > 0 ? E : 1) * sizeof(int *));
    if (edgeList == NULL) {
        return NULL;
    }

    for (i = 0; i < E; ++i) {
        edgeList[i] = (int *)malloc(2 * sizeof(int));
        if (edgeList[i] == NULL) {
            int j;
            for (j = 0; j < i; ++j) {
                free(edgeList[j]);
            }
            free(edgeList);
            return NULL;
        }
    }

    for (u = 0; u < N; ++u) {
        for (v = u + 1; v < N; ++v) {
            pairs[k][0] = u;
            pairs[k][1] = v;
            ++k;
        }
    }

    seedRandomOnce();
    shufflePairs(pairs, total);

    for (i = 0; i < E; ++i) {
        edgeList[i][0] = pairs[i][0];
        edgeList[i][1] = pairs[i][1];
    }

    return edgeList;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    int maxEdges;
    int pairs[9900][2];
    int **matrix;
    int u, v, k = 0, i;

    if (N < 1 || N > 100 || E < 0 ||
        (Directed != 0 && Directed != 1)) {
        return NULL;
    }

    maxEdges = Directed ? N * (N - 1) : N * (N - 1) / 2;
    if (E > maxEdges) {
        return NULL;
    }

    matrix = allocateMatrix(N, N);
    if (matrix == NULL) {
        return NULL;
    }

    if (Directed) {
        for (u = 0; u < N; ++u) {
            for (v = 0; v < N; ++v) {
                if (u != v) {
                    pairs[k][0] = u;
                    pairs[k][1] = v;
                    ++k;
                }
            }
        }
    } else {
        for (u = 0; u < N; ++u) {
            for (v = u + 1; v < N; ++v) {
                pairs[k][0] = u;
                pairs[k][1] = v;
                ++k;
            }
        }
    }

    seedRandomOnce();
    shufflePairs(pairs, maxEdges);

    for (i = 0; i < E; ++i) {
        u = pairs[i][0];
        v = pairs[i][1];
        matrix[u][v] = 1;
        if (!Directed) {
            matrix[v][u] = 1;
        }
    }

    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    int i, j;

    if (N < 1 || N > 100 || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: invalid input to printDegree.\n");
        return;
    }

    for (i = 0; i < N; ++i) {
        int outDegree = 0;
        int inDegree = 0;

        for (j = 0; j < N; ++j) {
            outDegree += adjMatrix[i][j];
            if (Directed) {
                inDegree += adjMatrix[j][i];
            }
        }

        if (Directed) {
            printf("Node %d: in-degree = %d, out-degree = %d\n",
                   i, inDegree, outDegree);
        } else {
            printf("Node %d: degree = %d\n", i, outDegree);
        }
    }
}
