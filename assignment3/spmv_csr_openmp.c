#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <omp.h>
typedef struct {
    int num_rows;
    int num_cols;
    int nnz;
    double* values;
    int* col;
    int* rowptr;
} CSR_matrix;

void matrix_to_CSR(CSR_matrix *ptr, double *matrix, int n_rows, int n_cols){
    ptr->num_rows  = n_rows;
    ptr->num_cols = n_cols;
    ptr->nnz = 0;

    for(int i = 0; i < n_rows; i++) {
        for(int j = 0; j < n_cols; j++) {
            if(matrix[i*n_cols + j] != 0) {
                ptr->nnz++;
            }
        }
    }

    ptr->values = (double *)malloc(sizeof(double)*ptr->nnz);
    ptr->col = (int *)malloc(sizeof(int) * ptr->nnz);
    ptr->rowptr = (int *)malloc(sizeof(int)*(n_rows+1));

    int k=0;
    ptr->rowptr[0] = 0;
    for(int i = 0; i < n_rows; i++) {
        for(int j = 0; j < n_cols; j++) {
            if(matrix[i*n_cols + j] != 0) {
                ptr->col[k] = j;
                ptr->values[k] = matrix[i*n_cols + j];
                k++;
            }
        }
        ptr->rowptr[i+1] = k;
    }


}

void CSR_matvec(CSR_matrix *ptr, double *vector, double *output, int num_threads){

    omp_set_num_threads(num_threads);
    int i, j;
    #pragma omp parallel for schedule(static, ptr->nnz/num_threads)
    for(i=0; i<ptr->num_rows; i++){
        for(j=ptr->rowptr[i]; j<ptr->rowptr[i+1]; j++){
            output[i] = output[i] + ptr->values[j]*vector[ptr->col[j]];
        }
    }
}

int main(int argc, char* argv[]) {
    int n_rows = atoi(argv[1]);
    int n_cols = atoi(argv[2]);

    double density = 0.2;

    double* matrix = (double*) malloc(n_rows * n_cols * sizeof(double));

    for (int i = 0; i < n_rows; i++) {
        for (int j = 0; j < n_cols; j++) {
            if ((double)rand()/RAND_MAX < density) {
                matrix[i*n_cols + j] = (double)rand()/RAND_MAX;
            } else {
                matrix[i*n_cols + j] = 0;
            }
        }
    }

//     for (int i = 0; i < n_rows; i++) {
//         for (int j = 0; j < n_cols; j++) {
//             printf("%lf ", matrix[i*n_cols + j]);
//         }
//         printf("\n");
//     }

    CSR_matrix *matrix_A;

    matrix_A = (CSR_matrix *)malloc(sizeof(CSR_matrix));

    matrix_to_CSR(matrix_A, matrix, n_rows, n_cols);
//     for(int i = 0; i<matrix_A->num_rows+1; i++){
//         printf("%d ", matrix_A->rowptr[i]);
//     }
//     printf("\n");
//     for(int i = 0; i<matrix_A->nnz; i++){
//         printf("%d ", matrix_A->col[i]);
//     }
//     printf("\n");
//     for(int i = 0; i<matrix_A->nnz; i++){
//         printf("%lf ", matrix_A->values[i]);
//     }
//     printf("\n");
    double *vector = (double*)malloc(n_cols* sizeof(double));
    for (int i = 0; i < n_cols; i++) {
         vector[i] = (double)rand()/RAND_MAX;
     }

    double *output = (double*)calloc(n_rows, sizeof(double));


    struct timespec mt1, mt2;
    //Variable for time delta calculating
    long int tt;

    //Get current time
    clock_gettime (CLOCK_REALTIME, &mt1);

    CSR_matvec(matrix_A, vector, output, atoi(argv[3]));

    //Get current time again
    clock_gettime (CLOCK_REALTIME, &mt2);

    //Calculate the delta between two timestamps
    tt=1000000000*(mt2.tv_sec - mt1.tv_sec)+(mt2.tv_nsec - mt1.tv_nsec);

    //Print the delta
    printf ("Time spent: %ld nsec / %ld ms\n", tt, tt/1000000);



//     for (int i = 0; i < n_cols; i++) {
//          printf("%lf ", vector[i]);
//     }
//     printf("\n");
//     for (int i = 0; i < n_rows; i++) {
//         printf("%lf ", output[i]);
//     }
//     printf("\n");

    free(output);
    free(vector);
    free(matrix_A->values);
    free(matrix_A->rowptr);
    free(matrix_A->col);
    free(matrix_A);
    free(matrix);

    return 0;
}
