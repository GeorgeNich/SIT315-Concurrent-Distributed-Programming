# Shared-Memory Parallelism

Vector addition implemented three ways on a shared-memory machine, to compare
manual threading against compiler-directed parallelism.

- **01-sequential-vector-add** — single-threaded baseline
- **02-pthread-vector-add** — manual thread management with POSIX threads:
  splitting the work into ranges and joining
- **03-openmp-vector-add** — the same parallelism expressed with OpenMP
  pragmas, letting the compiler manage the threads

Building:
```bash
g++ 02-pthread-vector-add.cpp -pthread -o pthread
g++ 03-openmp-vector-add.cpp -fopenmp -o openmp
```
