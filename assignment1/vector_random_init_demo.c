#include<stdio.h>
#include<stdlib.h>

int main(int argc, char *argv[]){
    float matrix_A[220];
    float matrix_B[220];
    
    float a = 10.0;

    for(int i=0; i < 512; i++){
        matrix_A[i] = ((float)rand()/(float)(RAND_MAX) * a);
        matrix_B[i] = ((float)rand()/(float)(RAND_MAX) * a);
    }
}
