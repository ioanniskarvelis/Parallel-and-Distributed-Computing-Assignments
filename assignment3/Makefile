CC=gcc
CFLAGS=-O3 -fopenmp -Wall

.PHONY: all
all: spmv_csr_serial spmv_csr_openmp

spmv_csr_serial: spmv_csr_serial.c
	$(CC) -Wall -o spmv_csr_serial spmv_csr_serial.c

spmv_csr_openmp: spmv_csr_openmp.c
	$(CC) $(CFLAGS) -o spmv_csr_openmp spmv_csr_openmp.c

.PHONY: clean
clean:
	rm -f spmv_csr_serial spmv_csr_openmp
