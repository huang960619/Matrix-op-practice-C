#include "matrix op.h"

// 計算 3x3 矩陣的行列式 (Determinant)
// 參數：
//   matrixA: 指向包含 9 個 float 的一維陣列 (Row-major 排列: 索引為 i * 3 + j)
//   result : 指向單一 float 變數，用來儲存計算結果
void MatrixDet3x3(float* matrixA, float* result) {
    // 將 3x3 矩陣的 9 個元素取出來，對應講義公式：
    // | a b c |   索引: | 0 1 2 |
    // | d e f |         | 3 4 5 |
    // | g h i |         | 6 7 8 |
    float a = matrixA[0], b = matrixA[1], c = matrixA[2];
    float d = matrixA[3], e = matrixA[4], f = matrixA[5];
    float g = matrixA[6], h = matrixA[7], i = matrixA[8];

    // 依照公式 det(A) = a(ei - fh) - b(di - fg) + c(dh - eg) 計算
    float det = a * (e * i - f * h)
              - b * (d * i - f * g)
              + c * (d * h - e * g);

    // 將結果寫入 result 指標所指向的變數
    *result = det;
}

// 計算 3x3 矩陣的伴隨矩陣 (Adjoint Matrix)
// 參數：
//   matrixA: 指向包含 9 個 float 的一維陣列 (輸入矩陣)
//   result : 指向包含 9 個 float 的一維陣列 (輸出結果)
void MatrixAdjoint3x3(float* matrixA, float* result) {
    float cofactor[9]; // 暫存餘因子矩陣 (Cofactor Matrix)

    // 外層兩個迴圈：依序決定目前要計算哪一個位置 (i 列, j 欄) 的餘因子
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float sub[4];  // 存放刪除第 i 列、第 j 欄後剩下的 2x2 子矩陣 (共 4 個元素)
            int idx = 0;   // sub 陣列的寫入索引 (0 ~ 3)

            // 內層兩個迴圈：掃描原本 3x3 矩陣的所有元素 (r 列, c 欄)
            for (int r = 0; r < 3; r++) {
                if (r == i) continue; // 跳過第 i 列

                for (int c = 0; c < 3; c++) {
                    if (c == j) continue; // 跳過第 j 欄

                    // 將未被刪除的元素依序放入 sub 陣列
                    sub[idx] = matrixA[r * 3 + c];
                    idx++;
                }
            }

            // 計算 2x2 子矩陣的行列式：ad - bc
            float det2x2 = sub[0] * sub[3] - sub[1] * sub[2];

            // 根據 (-1)^(i+j) 決定正負號：
            // i + j 為偶數 -> +1，奇數 -> -1
            float sign = ((i + j) % 2 == 0) ? 1.0f : -1.0f;

            // 存入餘因子矩陣的 (i, j) 位置
            cofactor[i * 3 + j] = sign * det2x2;
        }
    }

    // 將餘因子矩陣轉置，得到伴隨矩陣 adj(A) = C^T
    // 原本的 (i, j) 元素會放到結果的 (j, i) 位置
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[j * 3 + i] = cofactor[i * 3 + j];
        }
    }
}