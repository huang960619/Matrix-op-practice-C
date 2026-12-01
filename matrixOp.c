#include "matrixOp.h"

void MatrixTranspose(float* matrixA, float* result) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[j * 3 + i] = matrixA[i * 3 + j];
        }
    }
}