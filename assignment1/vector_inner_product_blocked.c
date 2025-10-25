#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//k=1
void inner_product1(float v[], float u[], int n)
{   
    int calcs = 0;
    float result = 0.0;
    clock_t start, end;
    double cpu_time;

    start = clock();
    for (int i = 0; i < n; i++, calcs++){
        result += v[i]*u[i];
    }
    end = clock();
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("%f %f\n", start, end);
    printf("Inner product 1\n");
    printf("Calculation: %d, Result: %f, Time: %.16lf\n", calcs, result, cpu_time);
}
//k=2
void inner_product2(float v[], float u[], int n)
{   
    int calcs = 0;
    float result = 0.0;
    clock_t start, end;
    double cpu_time;

    start = clock();
    for (int i = 0; i < n; i=i+2, calcs++){
        result += (v[i]*u[i] + v[i+1]*u[i+1]);
    }
    end = clock();
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Inner product 2\n");
    printf("Calculation: %d, Result: %f, Time: %lf\n", calcs, result, cpu_time);
}
//k=4
void inner_product3(float v[], float u[], int n)
{
    int calcs = 0;
    float result = 0.0;
    clock_t start, end;
    double cpu_time;
    
    start = clock();
    for (int i = 0; i < n; i=i+4, calcs++){
        result += (v[i]*u[i] + v[i+1]*u[i+1] + v[i+2]*u[i+2] + v[i+3]*u[i+3]);
    }
    end = clock();
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Inner product 3\n");
    printf("Calculation: %d, Result: %f, Time: %lf\n", calcs, result, cpu_time);
}
//k=8
void inner_product4(float v[], float u[], int n)
{
    int calcs = 0;
    float result = 0.0;
    clock_t start, end;
    double cpu_time;

    start = clock();
    for (int i = 0; i < n; i=i+8, calcs++){
        result += (v[i]*u[i] + v[i+1]*u[i+1] + v[i+2]*u[i+2] + v[i+3]*u[i+3] + 
        v[i+4]*u[i+4] + v[i+5]*u[i+5] + v[i+6]*u[i+6] + v[i+7]*u[i+7]);
    }
    end = clock();
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Inner product 4\n");
    printf("Calculation: %d, Result: %f, Time: %lf\n", calcs, result, cpu_time);
}
//k=16
void inner_product5(float v[], float u[], int n)
{
    int calcs = 0;
    float result = 0.0;
    clock_t start, end;
    double cpu_time;

    start = clock();
    for (int i = 0; i < n; i=i+16, calcs++){
        result += (v[i]*u[i] + v[i+1]*u[i+1] + v[i+2]*u[i+2] + v[i+3]*u[i+3] + 
        v[i+4]*u[i+4] + v[i+5]*u[i+5] + v[i+6]*u[i+6] + v[i+7]*u[i+7] + 
        v[i+8]*u[i+8] + v[i+9]*u[i+9] + v[i+10]*u[i+10] + v[i+11]*u[i+11] +
        v[i+12]*u[i+12] + v[i+13]*u[i+13] + v[i+14]*u[i+14] + v[i+15]*u[i+15]);
    }
    end = clock();
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Inner product 5\n");
    printf("Calculation: %d, Result: %f, Time: %lf\n", calcs, result, cpu_time);
}

int main(int argc, char *argv[]){
    float matrix_A[220];
    float matrix_B[220];
    
    float a = 10.0;

    for(int i=0; i < 220; i++){
        matrix_A[i] = ((float)rand()/(float)(RAND_MAX) * a);
        matrix_B[i] = ((float)rand()/(float)(RAND_MAX) * a);
    }

    inner_product1(matrix_A, matrix_B, 220);
    inner_product2(matrix_A, matrix_B, 220);
    inner_product3(matrix_A, matrix_B, 220);
    inner_product4(matrix_A, matrix_B, 220);
    inner_product5(matrix_A, matrix_B, 220);
}
