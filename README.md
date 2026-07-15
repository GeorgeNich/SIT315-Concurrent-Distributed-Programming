# Concurrent and Distributed Programming (C++)

A collection of concurrent, parallel, and distributed programming exercises in
C++, progressing from embedded microcontroller programming through shared-memory
parallelism to distributed and GPU computing. Each technique is implemented from
scratch and benchmarked against a sequential baseline.

Originally built as coursework for SIT315 (Concurrent and Distributed
Programming) at Deakin University, 2022. Cleaned up and documented here.

## What's in here

| Folder | Focus | Tech |
|--------|-------|------|
| [`01-embedded-arduino`](./01-embedded-arduino) | Interrupt-driven embedded programming | C++ (Arduino), hardware/timer interrupts |
| [`02-shared-memory-parallelism`](./02-shared-memory-parallelism) | Parallel vector addition | PThreads, OpenMP |
| [`03-distributed-and-gpu`](./03-distributed-and-gpu) | Distributed and GPU computing | MPI, OpenCL |
| [`04-parallel-matrix-multiplication`](./04-parallel-matrix-multiplication) | The same problem solved four ways, benchmarked | Sequential, PThreads, OpenMP, MPI+OpenMP |

## The headline: parallel matrix multiplication

The most complete piece of work here solves matrix multiplication four different
ways and measures each one over 100 runs. The point isn't the matrix
multiplication itself — it's demonstrating that the same problem can be
decomposed across threads, processes, and devices, and measuring what each
approach actually buys you.

Averaged timings for a 300×300 matrix (100 iterations each):

| Approach | Avg time (300×300) | Speedup vs sequential |
|----------|-------------------:|----------------------:|
| Sequential | ~137 ms | 1× (baseline) |
| PThreads (4 threads) | ~29 ms | ~4.6× |

The PThreads result lands close to the theoretical 4× ceiling for four threads,
which is what you'd hope to see for an embarrassingly parallel workload with low
coordination overhead. Raw per-run outputs are in
[`04-parallel-matrix-multiplication/benchmarks`](./04-parallel-matrix-multiplication/benchmarks).

## Concepts covered

- **Concurrency vs parallelism** — interrupts and threads vs genuinely
  simultaneous execution
- **Shared-memory parallelism** — PThreads (manual thread management) and OpenMP
  (compiler-directed)
- **Distributed-memory parallelism** — MPI message passing between processes
- **Heterogeneous computing** — OpenCL kernels running on the GPU
- **Benchmarking** — `std::chrono` timing, averaging over many runs, comparing
  against a sequential baseline

## Building

The parallel programs need the relevant toolchain/flags:

```bash
# OpenMP
g++ 03-openmp.cpp -fopenmp -o openmp

# PThreads
g++ 02-pthreads.cpp -pthread -o pthreads

# MPI
mpic++ 04-mpi-openmp.cpp -fopenmp -o mpi_openmp && mpirun -np 4 ./mpi_openmp

# OpenCL (link against the OpenCL library)
g++ 04-opencl-vector-add.cpp -lOpenCL -o opencl
```

The Arduino files in `01-embedded-arduino` are written for the Arduino/TinkerCad
environment rather than a desktop compiler.
