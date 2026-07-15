# Parallel Matrix Multiplication

The same problem — multiplying two square matrices — solved four ways and
benchmarked over 100 runs each. The goal is to compare parallelisation
strategies on an identical workload.

- **01-sequential** — single-threaded baseline
- **02-pthreads** — POSIX threads splitting the rows across 4 threads
- **03-openmp** — OpenMP pragma-based parallelism
- **04-mpi-openmp** — hybrid: MPI distributes work across processes, OpenMP
  parallelises within each process

## Results

Averaged over 100 iterations (microseconds):

| Approach | 200×200 | 300×300 |
|----------|--------:|--------:|
| Sequential | ~37,500 | ~136,700 |
| PThreads (4 threads) | ~8,300 | ~29,400 |

At 300×300 the PThreads version is ~4.6× faster than sequential — close to the
theoretical 4× ceiling for four threads, as expected for a workload with little
inter-thread coordination.

Raw per-run outputs are in [`benchmarks`](./benchmarks). Files are named by
approach and matrix size (e.g. `pthread_parallel300.txt`).

## Building

```bash
g++ 01-sequential.cpp -o sequential
g++ 02-pthreads.cpp -pthread -o pthreads
g++ 03-openmp.cpp -fopenmp -o openmp
mpic++ 04-mpi-openmp.cpp -fopenmp -o mpi_openmp && mpirun -np 4 ./mpi_openmp
```
