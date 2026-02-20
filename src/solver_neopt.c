/*
 * Tema 2 ASC
 * 2025 Spring
 */
#include "utils.h"

/*
 * Add your unoptimized implementation here
 */

void compute_matrix_transpose(int N, double *A, double **result) {
    double *At = *result;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            At[j * N + i] = A[i * N + j];
        }
    }
}

// generic matrix multiplication function
void compute_matrix_vector_multiplication(int N, double *A, double *x, double **resulted_matrix) {
    double *result = *resulted_matrix;

    for (int i = 0; i < N; i++) {
        result[i] = 0.0;
        for (int k = 0; k < N; k++) {
            result[i] += A[i * N + k] * x[k];
        }
    }
}

void compute_matrix_multiplication(int N, double *A, double *B, double **resulted_matrix) {
    double *result = *resulted_matrix;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i * N + j] = 0.0;
            for (int k = 0; k < N; k++) {
                result[i * N + j] += A[N * i + k] * B[k * N + j];
            }
        }
    }
}

void print_matrix(int N, double *A) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
                printf("%.6f ", A[i * N + j]);
        }

        printf("\n");
    }
}

double* my_solver(int N, double *A, double *B, double *x) {
        int operation_index = 0;

        double *At = (double *) calloc(N * N, sizeof(double));
        compute_matrix_transpose(N, A, &At);

        double *C = (double *) calloc(N * N, sizeof(double));
        compute_matrix_multiplication(N, B, At, &C);

        double *Ct = (double *) calloc(N * N, sizeof(double));
        compute_matrix_transpose(N, C, &Ct);

        double *D = (double *) calloc(N * N, sizeof(double));
        compute_matrix_multiplication(N, Ct, A, &D);

        double *y = (double *) calloc(N, sizeof(double));
        double *x_buffer = (double *) calloc(N, sizeof(double));
	
        while (operation_index < N) {
             compute_matrix_vector_multiplication(N, Ct, x, &y);
             compute_matrix_vector_multiplication(N, C, y, &x_buffer);

             double *tmp = x;
             x = x_buffer;
             x_buffer = tmp;

             operation_index += 1;
        }

        compute_matrix_vector_multiplication(N, D, x, &y);

        free(C);
        free(D);
        free(Ct);
        free(At);
        free(x_buffer);

        return y;
}
