#include "matrix op.h"


void MatrixDet3x3(float* matrixA, float* result) {
  
    float a = matrixA[0], b = matrixA[1], c = matrixA[2];
    float d = matrixA[3], e = matrixA[4], f = matrixA[5];
    float g = matrixA[6], h = matrixA[7], i = matrixA[8];

    
    float det = a * (e * i - f * h)
              - b * (d * i - f * g)
              + c * (d * h - e * g);

  
    *result = det;
}


void MatrixAdjoint3x3(float* matrixA, float* result) {
    float cofactor[9];

    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float sub[4];  
            int idx = 0;  

           
            for (int r = 0; r < 3; r++) {
                if (r == i) continue; 

                for (int c = 0; c < 3; c++) {
                    if (c == j) continue; 
                   
                    sub[idx] = matrixA[r * 3 + c];
                    idx++;
                }
            }

           
            float det2x2 = sub[0] * sub[3] - sub[1] * sub[2];

            
            float sign = ((i + j) % 2 == 0) ? 1.0f : -1.0f;

           
            cofactor[i * 3 + j] = sign * det2x2;
        }
    }

    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[j * 3 + i] = cofactor[i * 3 + j];
        }
    }
}