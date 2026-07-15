#include <cstdio>
#include <cstring>
#include <mpi.h>


MPI_Status role;

// send message if master
void sendtoMaster()
{
    // auto var since hello world is declared
    auto message = "Hello World!";


    // savethe amount of operations and save to the local var called operation
    int operations;
    MPI_Comm_size(MPI_COMM_WORLD, &operations);

    // use forloop to send a message for the amount of threads declared
    for (int index = 1; index < operations; index++)
    {
        // MPI_send messages
        MPI_Send(message, strlen(message) + 1, MPI_CHAR, index, 0, MPI_COMM_WORLD);
    }
}

// recieve message if worker
void sendtoWorker()
{
    // local variables for worker
    int buffer_length;
    char recievedmessage[buffer_length];

    // MPI_Probe probes for incoming message
    // and MPI_Get_count is used to automatically get the buffer lenth of chars from the message
    MPI_Probe(0, 0, MPI_COMM_WORLD, &role);// probe for an incoming message from 0
    MPI_Get_count(&role, MPI_CHAR, &buffer_length);

    // save the recieved message characters into the recievedmessage buffer variable
    MPI_Recv(&recievedmessage[0], buffer_length, MPI_CHAR, 0, MPI_ANY_TAG, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    printf("message is: %s\n", recievedmessage);
}

int main(int argc, char** argv) // MAIN
{
    // start the MPI
    MPI_Init(&argc,&argv);

    // save id of the operating node
    int Id;
    MPI_Comm_rank(MPI_COMM_WORLD, &Id);

    if (Id == 0) // 0 is host id
    {
        sendtoMaster();
    }
    if (Id != 0)
    {
        sendtoWorker();
    }

    // terminate the MPi enviroment
    MPI_Finalize();
}

/*
DO NOT NEED
 */

/*

    // Get the number of tasks/process
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
*/
