CC=gcc
CFLAGS=-O3 -fopenmp -Wall

.PHONY: all
all: monte_carlo_serial monte_carlo_openmp

monte_carlo_serial: monte_carlo_integration_serial.c
	$(CC) $(CFLAGS) -o monte_carlo_serial monte_carlo_integration_serial.c -lm

monte_carlo_openmp: monte_carlo_integration_openmp.c
	$(CC) $(CFLAGS) -o monte_carlo_openmp monte_carlo_integration_openmp.c -lm

.PHONY: clean
clean:
	rm -f monte_carlo_serial monte_carlo_openmp
