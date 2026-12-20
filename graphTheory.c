#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_NODES 1
#define MAX_NODES 100

static void ensureSeeded(void) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
}

static int** allocateMatrix(int rows, int cols) {
    int allocRows = (rows > 0) ? rows : 1;
    int** mat = (int**)malloc((size_t)allocRows * sizeof(int*));
    if (mat == NULL) return NULL;

    if (rows == 0) {
        mat[0] = NULL;
        return mat;
    }
    for (int i = 0; i < rows; i++) {
        mat[i] = (int*)calloc((size_t)cols, sizeof(int));
        if (mat[i] == NULL) {
            for (int j = 0; j < i; j++) free(mat[j]);
            free(mat);
            return NULL;
        }
    }
    return mat;
}

int** createGraph(int N, int E) {
    if (N < MIN_NODES || N > MAX_NODES) return NULL;
    int maxEdges = (N * (N - 1)) / 2;
    if (E < 0 || E > maxEdges) return NULL;

    int** edgeList = allocateMatrix(E, 2);
    if (edgeList == NULL) return NULL;
    if (E == 0) return edgeList;

    ensureSeeded();
    int (*pool)[2] = malloc((size_t)maxEdges * sizeof(*pool));
    if (pool == NULL) {
        for (int i = 0; i < E; i++) free(edgeList[i]);
        free(edgeList);
        return NULL;
    }

    int idx = 0;
    for (int u = 0; u < N; u++) {
        for (int v = u + 1; v < N; v++) {
            pool[idx][0] = u;
            pool[idx][1] = v;
            idx++;
        }
    }

    for (int i = 0; i < E; i++) {
        int j = i + rand() % (maxEdges - i);
        int tmp0 = pool[i][0], tmp1 = pool[i][1];
        pool[i][0] = pool[j][0]; pool[i][1] = pool[j][1];
        pool[j][0] = tmp0; pool[j][1] = tmp1;

        edgeList[i][0] = pool[i][0];
        edgeList[i][1] = pool[i][1];
    }

    free(pool);
    return edgeList;
}

int** createAdjacencyMatrix(int N, int E, int Directed) {
    if (N < MIN_NODES || N > MAX_NODES) return NULL;
    if (Directed != 0 && Directed != 1) return NULL;

    int maxEdges = Directed ? N * (N - 1) : (N * (N - 1)) / 2;
    if (E < 0 || E > maxEdges) return NULL;

    int** mat = allocateMatrix(N, N);
    if (mat == NULL) return NULL;
    if (E == 0) return mat;

    ensureSeeded();
    int (*pool)[2] = malloc((size_t)maxEdges * sizeof(*pool));
    if (pool == NULL) {
        for (int i = 0; i < N; i++) free(mat[i]);
        free(mat);
        return NULL;
    }

    int idx = 0;
    for (int u = 0; u < N; u++) {
        int startV = Directed ? 0 : u + 1;
        for (int v = startV; v < N; v++) {
            if (u != v) {
                pool[idx][0] = u;
                pool[idx][1] = v;
                idx++;
            }
        }
    }

    for (int i = 0; i < E; i++) {
        int j = i + rand() % (maxEdges - i);
        int tmp0 = pool[i][0], tmp1 = pool[i][1];
        pool[i][0] = pool[j][0]; pool[i][1] = pool[j][1];
        pool[j][0] = tmp0; pool[j][1] = tmp1;

        int u = pool[i][0], v = pool[i][1];
        mat[u][v] = 1;
        if (!Directed) mat[v][u] = 1;
    }

    free(pool);
    return mat;
}

void printDegree(int N, int** adjMatrix, int Directed) {
    if (N < MIN_NODES || N > MAX_NODES || adjMatrix == NULL || (Directed != 0 && Directed != 1)) {
        printf("Error: Invalid input parameters passed to printDegree.\n");
        return;
    }
    for (int i = 0; i < N; i++) {
        int rowSum = 0, colSum = 0;
        for (int j = 0; j < N; j++) {
            rowSum += adjMatrix[i][j];
            colSum += adjMatrix[j][i];
        }
        if (Directed) {
            printf("Node %d: in-degree = %d, out-degree = %d\n", i, colSum, rowSum);
        } else {
            printf("Node %d: degree = %d\n", i, rowSum);
        }
    }
}