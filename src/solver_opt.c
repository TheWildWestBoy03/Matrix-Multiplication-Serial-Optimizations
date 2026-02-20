/*
 * Tema 2 ASC
 * 2025 Spring
 */
#include "utils.h"

/*
 * Add your optimized implementation here
 */
void compute_matrix_transpose(int N, double *A, double **At)
{
    double *res = *At;

    for (int i = 0; i < N; ++i)
    {
        double *a_address = &A[i * N];
        double *res_address = &res[i];

        for (int j = 0; j < N; ++j)
        {
            *res_address = *a_address;
            ++a_address;
            res_address += N;
        }
    }
}

void compute_matrix_vector_multiplication(int N, double *A, double *B, double **result)
{
    double *res = *result;

    for (int i = 0; i < N; ++i)
    {
        register double sum = 0.0;
        double *A_address = &A[i * N];
        double *B_address = &B[0];

        for (int k = 0; k <= N - 4; k += 4)
        {
            sum += *A_address * *B_address;
            sum += *(A_address + 1) * *(B_address + 1);
            sum += *(A_address + 2) * *(B_address + 2);
            sum += *(A_address + 3) * *(B_address + 3);

            A_address += 4;
            B_address += 4;
        }

        *(res + i) = sum;
    }
}

void comp_matrix_matrix_multiplication(int N, double *A, double *B, double **result) {
    double *result_address = *result;
    int ii = 0, jj = 0, kk = 0, i = 0, j = 0, k = 0;
    int blockSize = 100;

    for (i = 0; i < N; i += blockSize) {
        for (j = 0; j < N; j += blockSize) {
            for (k = 0; k < N; k += blockSize) {
                for (ii = 0; ii < blockSize; ++ii) {
                    double *A_address = &A[(i + ii) * N + k];
                    double *partial_address = &result_address[(i + ii) * N + j];
                    for (jj = 0; jj < blockSize; ++jj) {
                        double *B_address = &B[(j + jj) * N + k];
                        register double sum = *(partial_address + jj);
                        for (kk = 0; kk <= blockSize - 5; kk += 5) {
                            sum += *(A_address + kk) * *(B_address + kk);
                            sum += *(A_address + kk + 1) * *(B_address + kk + 1);
                            sum += *(A_address + kk + 2) * *(B_address + kk + 2);
                            sum += *(A_address + kk + 3) * *(B_address + kk + 3);
                            sum += *(A_address + kk + 4) * *(B_address + kk + 4);
                        }

                        for (; kk < blockSize; k++) {
                            sum += *(A_address + kk) * *(B_address + kk);
                        }

                        *(partial_address + jj) = sum;
                    }
                }
            }
        }
    }
}

void compute_matrix_matrix_multiplication(int N, double *A, double *B, double **result)
{
    double *result_address = *result;

    for (int i = 0; i < N; ++i)
    {
        double *A_address = &A[i * N];
        double *result_cell = &result_address[i * N];

        for (int j = 0; j < N; ++j)
        {
            double *B_address = &B[j * N];
            register double sum = 0.0;

            for (int k = 0; k <= N - 4; k += 4)
            {
                sum += *(A_address + k) * *B_address;
                sum += *(A_address + k + 1) * *(B_address + 1);
                sum += *(A_address + k + 2) * *(B_address + 2);
                sum += *(A_address + k + 3) * *(B_address + 3);

                B_address += 4;
            }

            *result_cell = sum;
            ++result_cell;
        }
    }
}

void compute_matrix_transpose_multiplication(const int N, double *A, double *At, double **result)
{
    double *result_address = (*result);
    double *A_address = NULL, *At_address = NULL;

    for (int i = 0; i < N; ++i)
    {
        A_address = &A[i * N];

        for (int j = i; j < N; ++j)
        {
            register double sum = 0.0;
            At_address = &At[j * N];

            for (int k = 0; k < N; ++k)
            {
                sum += A_address[k] * At_address[k];
            }

            result_address[i * N + j] = sum;
            result_address[j * N + i] = sum;
        }
    }
}

double *my_solver(int N, double *A, double *B, double *x)
{
    int operation_index = 0;

    double *y = calloc(N, sizeof(double));
    double *C = calloc(N * N, sizeof(double));
    double *Ct = calloc(N * N, sizeof(double));
    double *CCt = calloc(N * N, sizeof(double));
    double *Ax = calloc(N, sizeof(double));
    double *x_buffer = calloc(N, sizeof(double));

    comp_matrix_matrix_multiplication(N, B, A, &C);         // second instruction with A instead of At
    compute_matrix_transpose(N, C, &Ct);                    // computing an useful Ct for the last instruction
    compute_matrix_transpose_multiplication(N, C, C, &CCt); // multiplication between C and Ct

    while (operation_index < N)
    {
        compute_matrix_vector_multiplication(N, CCt, x, &x_buffer);

        double *tmp = x;
        x = x_buffer;
        x_buffer = tmp;

        ++operation_index;
    }

    // this should compute the Ax product for the latest instruction
    compute_matrix_vector_multiplication(N, A, x, &Ax);

    // y = D * x = Ct * A * x = Ct * (A * x) -- less multiplications to compute
    compute_matrix_vector_multiplication(N, Ct, Ax, &y);

    free(C);
    free(Ct);
    free(Ax);
    free(CCt);
    free(x_buffer);

    return y;
}