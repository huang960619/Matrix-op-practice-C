#include<stdio.h>
#include"matrixop.h"
int main()
{
    float matrixA[9] = {1,2,3,4,5,6,7,8,9};
    float matrixB[9] = {9,8,7,6,5,4,3,2,1};
    float result[9];
    int i,j;
    MatrixAddition(matrixA,matrixB,result);

    printf("Result of Matrix Addition:\n");

    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            printf("%f ",result[i*3+j]);
        }
        printf("\n");
    }

    printf("\n");
    return 0;
}