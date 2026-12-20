
#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>

static int validNodeCount(int N)
{
    return N >= 1 && N <= 100;
}

static int **allocateMatrix(int rows, int cols)
{
    int **matrix = (int **)malloc((size_t)(rows == 0 ? 1 : rows) * sizeof(int *));
    if (matrix == NULL) return NULL;

    for (int i = 0; i < rows; ++i) {
        matrix[i] = (int *)calloc((size_t)cols, sizeof(int));
        if (matrix[i] == NULL) {
            for (int j = 0; j < i; ++j) free(matrix[j]);
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

int **createGraph(int N, int E)
{
    if (!validNodeCount(N) || E < 0 || E > N * (N - 1) / 2) return NULL;

    int **edges = allocateMatrix(E, 2);
    if (E > 0 && edges == NULL) return NULL;

    int count = 0;
    while (count < E) {
        int u = rand() % N;
        int v = rand() % N;
        if (u == v) continue;
        if (u > v) {
            int temp = u;
            u = v;
            v = temp;
        }

        int duplicate = 0;
        for (int i = 0; i < count; ++i) {
            if (edges[i][0] == u && edges[i][1] == v) {
                duplicate = 1;
                break;
            }
        }
        if (!duplicate) {
            edges[count][0] = u;
            edges[count][1] = v;
            ++count;
        }
    }
    return edges;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (!validNodeCount(N) || (Directed != 0 && Directed != 1)) return NULL;

    int maximum = Directed ? N * (N - 1) : N * (N - 1) / 2;
    if (E < 0 || E > maximum) return NULL;

    int **matrix = allocateMatrix(N, N);
    if (matrix == NULL) return NULL;

    int count = 0;
    while (count < E) {
        int u = rand() % N;
        int v = rand() % N;
        if (u == v || matrix[u][v] != 0) continue;

        if (!Directed && matrix[v][u] != 0) continue;

        matrix[u][v] = 1;
        if (!Directed) matrix[v][u] = 1;
        ++count;
    }
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (!validNodeCount(N) || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: invalid arguments to printDegree.\n");
        return;
    }

    for (int i = 0; i < N; ++i) {
        int rowSum = 0;
        int columnSum = 0;
        for (int j = 0; j < N; ++j) {
            rowSum += adjMatrix[i][j];
            columnSum += adjMatrix[j][i];
        }

        if (Directed) {
            printf("Node %d: in-degree = %d, out-degree = %d\n",
                   i, columnSum, rowSum);
        } else {
            printf("Node %d: degree = %d\n", i, rowSum);
        }
    }
}
