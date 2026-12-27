#include <stdio.h>
#include <math.h>
#include "matrix op.h"

#define EPSILON 1e-6f

void MatrixInverse3x3(float* matrixA, float* result) {
    float det = 0.0f;
    float adj[9] = {0};

    MatrixDet3x3(matrixA, &det);

    if (fabsf(det) < EPSILON) {
        printf("Error: Determinant is 0, matrix is singular.\n");
        for (int i = 0; i < 9; i++) {
            result[i] = 0.0f;
        }
        return;
    }

    MatrixAdjoint3x3(matrixA, adj);

    for (int i = 0; i < 9; i++) {
        result[i] = adj[i] / det;
    }
}

void MatrixPseudoInverse3x3(float* matrixA, float* result) {
    float det = 0.0f;
    MatrixDet3x3(matrixA, &det);

    if (fabsf(det) >= EPSILON) {
        MatrixInverse3x3(matrixA, result);
        return;
    }

    float AT[9] = {0};
    float ATA[9] = {0};
    float invATA[9] = {0};
    float lambda = 1e-4f;

    MatrixTranspose(matrixA, AT);
    MatrixMultiplication(AT, matrixA, ATA);

    ATA[0] += lambda;
    ATA[4] += lambda;
    ATA[8] += lambda;

    MatrixInverse3x3(ATA, invATA);
    MatrixMultiplication(invATA, AT, result);
}
