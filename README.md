# Parallel and Distributed Computing Assignments

Curated selection of coursework showcasing numerical methods, OpenMP parallelism, and sparse linear algebra. Files and targets are named descriptively for clarity.

## Structure
- assignment1-inner-product
  - vector_inner_product_blocked.c — blocked inner product variants (k=1,2,4,8,16)
  - vector_random_init_demo.c — simple array initialization demo
- assignment2-monte-carlo
  - monte_carlo_integration_serial.c — serial Monte Carlo integration
  - monte_carlo_integration_openmp.c — OpenMP Monte Carlo integration
  - Makefile — builds both serial and OpenMP versions
- assignment3-sparse-matrix
  - spmv_csr_serial.c — serial CSR SpMV
  - spmv_csr_openmp.c — OpenMP CSR SpMV
  - Makefile — builds both serial and OpenMP versions

## Build
- Requires GCC/Clang; OpenMP for parallel targets.
- Windows: prefer MSYS2/MinGW or WSL.

Example (assignment3):
```bash
cd assignment3-sparse-matrix
make
./spmv_csr_serial 1000 1000
./spmv_csr_openmp 1000 1000 8
```

## License
Educational material; feel free to reference with attribution.
