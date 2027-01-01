#include <stddef.h>

/* 輔助函式：計算 2x2 子矩陣行列式 (ad - bc) */
static float det2x2_local(float a, float b, float c, float d) {
    return a * d - b * c;
}

/* 輔助函式：避免出現 -0.0f，讓輸出與比對更乾淨 */
static float clean_zero(float v) {
    return (v == 0.0f) ? 0.0f : v;
}

/*
 * 計算 3x3 矩陣行列式
 * matrixA：長度 9 的 float 一維陣列 (row-major: i * 3 + j)
 * result ：指向單一 float 變數，儲存 det(A)
 * 公式：det(A) = a(ei - fh) - b(di - fg) + c(dh - eg)
 */
void MatrixDet3x3(float* matrixA, float* result) {
    if (matrixA == NULL || result == NULL) {
        return;
    }

    float a = matrixA[0 * 3 + 0];
    float b = matrixA[0 * 3 + 1];
    float c = matrixA[0 * 3 + 2];
    float d = matrixA[1 * 3 + 0];
    float e = matrixA[1 * 3 + 1];
    float f = matrixA[1 * 3 + 2];
    float g = matrixA[2 * 3 + 0];
    float h = matrixA[2 * 3 + 1];
    float k = matrixA[2 * 3 + 2];

    /* 依第一列展開，對應 2x2 子行列式 */
    float term1 = a * det2x2_local(e, f, h, k);
    float term2 = b * det2x2_local(d, f, g, k);
    float term3 = c * det2x2_local(d, e, g, h);

    *result = clean_zero(term1 - term2 + term3);
}

/*
 * 計算 3x3 矩陣伴隨矩陣 adj(A) = C^T
 * matrixA：長度 9 的 float 一維陣列 (row-major: i * 3 + j)
 * result ：長度 9 的 float 一維陣列，儲存伴隨矩陣
 */
void MatrixAdjoint3x3(float* matrixA, float* result) {
    if (matrixA == NULL || result == NULL) {
        return;
    }

    float cofactor[9];

    /* 外層 i：要刪除的列；內層 j：要刪除的欄 */
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float sub[4];
            int idx = 0;

            /* 收集移除第 i 列與第 j 欄後的 2x2 子矩陣元素 */
            for (int r = 0; r < 3; r++) {
                if (r == i) continue;
                for (int col = 0; col < 3; col++) {
                    if (col == j) continue;
                    sub[idx++] = matrixA[r * 3 + col];
                }
            }

            float minor_det = det2x2_local(sub[0], sub[1], sub[2], sub[3]);
            /* 依 (-1)^(i+j) 決定正負號（棋盤格 + - + / - + - / + - +） */
            float sign = ((i + j) % 2 == 0) ? 1.0f : -1.0f;
            cofactor[i * 3 + j] = clean_zero(sign * minor_det);
        }
    }

    /* 將餘因子矩陣轉置得到伴隨矩陣：adj[j][i] = cofactor[i][j] */
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[j * 3 + i] = cofactor[i * 3 + j];
        }
    }
}
