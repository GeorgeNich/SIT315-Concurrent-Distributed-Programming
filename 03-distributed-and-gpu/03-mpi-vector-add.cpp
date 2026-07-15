#include <mpi.h>
#include <iostream>
#include <cstdlib>
#include <chrono>
#include <time.h>
#include <cstdio>

using namespace std::chrono;
using namespace std;


void Randomisevectorelemts(int *vector, int vectorlength)
{
    for (int index = 0; index < vectorlength; index++)
    {
        // for i in index of vector[i] add a random number
        vector[index] = rand() % 100;
    }
}

int main(int argc, char** argv) {
    // assign the vector size
    unsigned long Vectorsize = 1000;
    //initiate random seed
    srand((unsigned)time(nullptr));

    // start the mpi runtime environment
    MPI_Init(&argc, &argv);

    const int tests = 10;
    for (int current_test = 0; current_test < tests; current_test++) {
        // dalloc memory for the vectors
        //   int *vector1, *vector2, *vector3 = new int[Vectorsize];

        int *vector1 = new int[Vectorsize];
        int *vector2 = new int[Vectorsize];
        int *vector3 = new int[Vectorsize];

        // put each element within the index through the random number generator
        Randomisevectorelemts(vector1, Vectorsize);
        Randomisevectorelemts(vector2, Vectorsize);

        // begin the time session
        auto beginning = high_resolution_clock::now();

        // Grab the ID of the process and the amount of processes
        int Id;
        int Operations;
        const auto Index = 0;
        MPI_Comm_rank(MPI_COMM_WORLD, &Id); // grab the process ID
        MPI_Comm_size(MPI_COMM_WORLD, &Operations); // grab the size of operations

        // divide vector size by operations and save as the partition length
        int length_of_Partition;
        length_of_Partition = Vectorsize / Operations;

        // insert partition length into temp arrays
        int *temparray1 = new int[length_of_Partition];
        int *temparray2 = new int[length_of_Partition];

        // MPIScatter
        // Here we are 'scattering' each array and equal size into a corresponding temp array of equal size
        MPI_Scatter(vector1, length_of_Partition, MPI_INT, temparray1, length_of_Partition, MPI_INT, Index,
                    MPI_COMM_WORLD);
        MPI_Scatter(vector2, length_of_Partition, MPI_INT, temparray2, length_of_Partition, MPI_INT, Index,
                    MPI_COMM_WORLD);

        // iterate through every element of temp array 1 and temp array 2 and save to temp array 1
        for (int index = 0; index < length_of_Partition; index++) {
            temparray1[index] += temparray2[index];
        }

        // MPI_Gather total values of both array in each index and assign them to the equal index of vector3 to give us the results
        MPI_Gather(temparray1, length_of_Partition, MPI_INT, vector3, length_of_Partition, MPI_INT, Index,
                   MPI_COMM_WORLD);

        auto end = high_resolution_clock::now();

        // measure the amount of time that was captured for comparison
        if (Id == Index) {
            auto Total_timetaken = duration_cast<microseconds>(end - beginning); // end time - beginning time will give us the time in which it took
            printf("The time it took for this vector addition to complete was: %li microseconds\n", Total_timetaken.count());   // print time taken
        }
        // delete all vector and temp arrays that were used and created
        delete[] vector1, vector2, vector3, temparray1, temparray2;

        // terminate the MPI runtime enviroment
        MPI_Finalize();
        // print true for debug
    }
    return 0;
}