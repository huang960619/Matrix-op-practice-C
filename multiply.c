#include "matrix op.h"

// 矩陣乘法
void MatrixMultiplication(float *a, float *b, float *result)
{
    float temp[9] = {0};

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                temp[i * 3 + j] += a[i * 3 + k] * b[k * 3 + j];
            }
        }
    }

    for (int i = 0; i < 9; i++)
    {
        result[i] = temp[i];
    }
}

// 逐元素乘法
void MatrixElementWiseMultiplication(float *a, float *b, float *result)
{
    for (int i = 0; i < 9; i++)
    {
        result[i] = a[i] * b[i];
    }
}