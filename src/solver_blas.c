/*
 * Tema 2 ASC
 * 2024 Spring
 */
#include "utils.h"
#include <cblas.h>

/*
 * Add your BLAS implementation here
 */
double* my_solver(int N, double *A, double *B, double *x) {
        double *C = calloc(N * N, sizeof(double));
        double *D = calloc(N * N, sizeof(double));
        double *y = calloc(N, sizeof(double));
        double *temp_x = calloc(N, sizeof(double));
        double operation_index = 0;
        double incrementor = 1;

        cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasTrans, N, N, N, 1.0, A, N, B, N, 0.0, C, N);
        cblas_dgemm(CblasRowMajor, CblasTrans, CblasNoTrans, N, N, N, 1.0, C, N, A, N, 0.0, D, N);

        while (operation_index < N) {
                cblas_daxpy(1, incrementor, &incrementor, 0, &operation_index, 1);
                cblas_dgemv(CblasRowMajor, CblasTrans, N, N, 1.0, C, N, x, 1, 0.0, y, 1);
                cblas_dgemv(CblasRowMajor, CblasNoTrans, N, N, 1.0, C, N, y, 1, 0.0, temp_x, 1);

                double *tmp;
                tmp = x;
                x = temp_x;
                temp_x = tmp;
        }

        cblas_dgemv(CblasRowMajor, CblasNoTrans, N, N, 1.0, D, N, x, 1, 0.0, y, 1);
        free(C);
        free(D);
        free(temp_x);

        return y;
}
