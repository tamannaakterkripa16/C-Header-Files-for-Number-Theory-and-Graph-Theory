#include <stdio.h>
#include <stdlib.h>

#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2026-2-60-346"

static void freeEdgeList(int **edgeList, int E)
{
    int i;

    if (edgeList == NULL) {
        return;
    }

    for (i = 0; i < E; ++i) {
        free(edgeList[i]);
    }
    free(edgeList);
}

static void freeIntMatrix(int **matrix, int N)
{
    int i;

    if (matrix == NULL) {
        return;
    }

    for (i = 0; i < N; ++i) {
        free(matrix[i]);
    }
    free(matrix);
}

static void printMatrix(int **matrix, int N)
{
    int i, j;

    for (i = 0; i < N; ++i) {
        for (j = 0; j < N; ++j) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

static void testUndirectedGraph(int run)
{
    int **matrix = createAdjacencyMatrix(5, 6, 0);
    int i, j, degreeSum = 0;

    printf("\nUndirected graph run %d (N=5, E=6):\n", run);
    if (matrix == NULL) {
        printf("Graph creation failed.\n");
        return;
    }

    printMatrix(matrix, 5);
    printDegree(5, matrix, 0);

    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 5; ++j) {
            degreeSum += matrix[i][j];
        }
    }
    printf("Handshaking check: sum of degrees = %d; 2E = 12. %s\n",
           degreeSum, degreeSum == 12 ? "PASS" : "FAIL");

    freeIntMatrix(matrix, 5);
}

static void testDirectedGraph(int run)
{
    int **matrix = createAdjacencyMatrix(5, 6, 1);
    int i, j, inSum = 0, outSum = 0;

    printf("\nDirected graph run %d (N=5, E=6):\n", run);
    if (matrix == NULL) {
        printf("Graph creation failed.\n");
        return;
    }

    printMatrix(matrix, 5);
    printDegree(5, matrix, 1);

    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 5; ++j) {
            outSum += matrix[i][j];
            inSum += matrix[j][i];
        }
    }
    printf("Directed check: sum of in-degrees = %d; sum of out-degrees = %d; E = 6. %s\n",
           inSum, outSum, (inSum == 6 && outSum == 6) ? "PASS" : "FAIL");

    freeIntMatrix(matrix, 5);
}

int main(void)
{
    int **edges;
    int i;

    printf("Student ID: %s\n", STUDENT_ID);

    printf("\nNUMBER THEORY TESTS\n");
    printf("GCD(48, 18) = %lld (expected 6)\n", GCD(48, 18));
    printf("GCD(0, 25) = %lld (expected 25)\n", GCD(0, 25));
    printf("GCD(999999999999999999, 999999999999999998) = %lld (expected 1)\n",
           GCD(999999999999999999LL, 999999999999999998LL));

    printf("\nisPrime(1) = %s (expected false)\n", isPrime(1) ? "true" : "false");
    printf("isPrime(17) = %s (expected true)\n", isPrime(17) ? "true" : "false");
    printf("isPrime(21) = %s (expected false)\n", isPrime(21) ? "true" : "false");
    printf("isPrime(999999999989) = %s (expected true)\n",
           isPrime(999999999989LL) ? "true" : "false");

    printf("\nnPr(5, 0) = %lld (expected 1)\n", nPr(5, 0));
    printf("nPr(5, 2) = %lld (expected 20)\n", nPr(5, 2));
    printf("nPr(20, 20) = %lld (expected 2432902008176640000)\n", nPr(20, 20));
    printf("nPr(-1, 2) = %lld (expected -1)\n", nPr(-1, 2));

    printf("\nnCr(10, 0) = %lld (expected 1)\n", nCr(10, 0));
    printf("nCr(5, 2) = %lld (expected 10)\n", nCr(5, 2));
    printf("nCr(60, 30) = %lld (expected 118264581564861424)\n", nCr(60, 30));
    printf("nCr(61, 2) = %lld (expected -1)\n", nCr(61, 2));

    printf("\nCREATE GRAPH TEST (N=5, E=4)\n");
    edges = createGraph(5, 4);
    if (edges == NULL) {
        printf("Graph creation failed.\n");
    } else {
        for (i = 0; i < 4; ++i) {
            printf("Edge %d: %d - %d\n", i, edges[i][0], edges[i][1]);
        }
        freeEdgeList(edges, 4);
    }

    testUndirectedGraph(1);
    testUndirectedGraph(2);
    testDirectedGraph(1);
    testDirectedGraph(2);

    printf("\nINVALID GRAPH INPUT TEST\n");
    edges = createGraph(5, 11);
    printf("createGraph(5, 11) returned %s (expected NULL)\n",
           edges == NULL ? "NULL" : "a graph");
    freeEdgeList(edges, 11);

    return 0;
}
