#include "matrix op.h"

void MatrixTranspose(float* matrixA, float* result) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[j * 3 + i] = matrixA[i * 3 + j];
        }
    }
}

void MatrixAddition(float* matrixA, float* matrixB, float* result) {
    for (int i = 0; i < 9; i++) {
        result[i] = matrixA[i] + matrixB[i];
    }
}

void MatrixDet2x2(float* matrixA, float* result) {
    *result = matrixA[0] * matrixA[3] - matrixA[1] * matrixA[2];
}
