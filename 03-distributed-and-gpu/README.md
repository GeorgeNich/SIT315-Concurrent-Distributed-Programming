# Distributed and GPU Computing

Moving beyond a single shared-memory process: message passing across processes
with MPI, and offloading compute to the GPU with OpenCL.

**MPI (distributed memory)**
- **01-mpi-communication** — master/worker message passing between processes
- **02-mpi-broadcast** — broadcasting data from the root to all processes
- **03-mpi-vector-add** — distributing a vector addition across MPI processes

**OpenCL (GPU)**
- **04-opencl-vector-add** — host program that sets up the OpenCL context,
  buffers, and command queue
- **vector_ops.cl** — the OpenCL kernel that runs on the device

Building:
```bash
mpic++ 03-mpi-vector-add.cpp -o mpi_vadd && mpirun -np 4 ./mpi_vadd
g++ 04-opencl-vector-add.cpp -lOpenCL -o opencl
```
