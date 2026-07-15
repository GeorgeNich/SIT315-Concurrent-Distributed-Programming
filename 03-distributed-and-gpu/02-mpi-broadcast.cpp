#include <cstdio>
#include <cstring>
#include <mpi.h>


int main(int argc, char** argv) {
    // Start MPI runtime
    MPI_Init(&argc, &argv);

    int role;
    auto index = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &role);

    auto message = "Hello World!";
    int buffer_length;
    buffer_length = strlen(message) + 1;
    char bufferMessage[buffer_length];

    if (role != index) {}
    else {
        strncpy(bufferMessage, message, buffer_length);
    }

    printf("Before my Bcast MPI implementation, the role ID is: %i buffer = %s\n", role, bufferMessage);

    MPI_Bcast(&bufferMessage[0], buffer_length, MPI_CHAR, index, MPI_COMM_WORLD);

    printf("After my Bcast MPI implementation, rank ID is: %i buffer = %s\n", role, bufferMessage);

    // Terminate the MPI runtime enviroment
    MPI_Finalize();

    return 0;
}