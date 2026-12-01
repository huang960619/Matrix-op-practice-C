#include "matrixOp.h"

int MatrixDet2x2(int A[2][2]) {
    return (A[0][0] * A[1][1]) - (A[0][1] * A[1][0]);
}