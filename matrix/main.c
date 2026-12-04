#include <stdio.h>
#include <stdint.h>
#include <assert.h>

typedef struct {
    uint32_t rows;
    uint32_t cols;
    float *data;
} Mat;

void mat_print(Mat m) {
    for (uint32_t r = 0; r < m.rows; r++) {
        for (uint32_t c = 0; c < m.cols; c++) {
            printf("%6.2f", m.data[r * m.cols + c]);
        }
        printf("\n");
    }
}

// c = a * b
// a: m x n, b: n x o, c: m x o
void mat_mul(Mat c, Mat a, Mat b) {
    assert(a.cols == b.rows);   // 中间要相等
    assert(c.rows == a.rows);   // 结果取两头
    assert(c.cols == b.cols);

    for (uint32_t i = 0; i < c.rows; i++) {         // m：遍历 C 的每一行
        for (uint32_t j = 0; j < c.cols; j++) {     // o：遍历 C 的每一列
            float sum = 0;
            for (uint32_t k = 0; k < a.cols; k++) { // n：被消掉的维度
                sum += a.data[i * a.cols + k] * b.data[k * b.cols + j];
            }
            c.data[i * c.cols + j] = sum;
        }
    }
}

int main(void) {
    // 小明小红买水果：2 人 x 3 种水果
    Mat a = {2, 3, (float[]){1, 2, 3, 4, 5, 6}};
    // 3 种水果 x

