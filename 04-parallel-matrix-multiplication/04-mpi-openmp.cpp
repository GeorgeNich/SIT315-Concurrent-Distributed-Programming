#include <cstdio>
#include <cstring>
#include <time.h>
#include <mpi.h> // mpi.h
#include <iostream>
#include <fstream> // txt file output
#include <chrono> // time cast
#include <omp.h>

using namespace std::chrono;
using namespace std;

int matrix_dimensions = 300;
int Iterations = 100;

void Random_Matrix_Number_Generator(int* incomingmatrix, const int incomingsize)
{
    for (int index = 0; index < incomingsize * incomingsize; index++) {
        incomingmatrix[index] = rand() % 100; // rand fill
    }
}

void Create_Matrix_Layout(int* incomingmatrix, const int incomingsize)
{
    for (int index = 0; index < incomingsize * incomingsize; index++) { // matrix dimensions
        incomingmatrix[index] = 0; // set all element at all index spots to 0 for the layout n x n
    }
}



int main(int argc, char** argv)
{
    srand((unsigned)time(0));

    // start mpi runtime
    MPI_Init(&argc, &argv); // inisitliase mpi runtime

    // get the ID and length of  data
    int ID, length;
    const int Index_root__const = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &ID);
    MPI_Comm_size(MPI_COMM_WORLD, &length);

    int *matrix_1 = new int[matrix_dimensions * matrix_dimensions];
    int *matrix_2 = new int[matrix_dimensions * matrix_dimensions];
    int *matrix_3 = new int[matrix_dimensions * matrix_dimensions];

    if (ID == Index_root__const) {
        Random_Matrix_Number_Generator(matrix_1, matrix_dimensions);
        Random_Matrix_Number_Generator(matrix_2, matrix_dimensions);
    }

    const int length_of_Partition = matrix_dimensions * matrix_dimensions / length; // n x n matrix of equal dimenision guarantee an equal divide of the matrix to spread amongst the nodes





    int *temparray1 = new int[length_of_Partition];
    int *temparray2 = new int[length_of_Partition];
    auto begin = high_resolution_clock::now(); // start timer
    MPI_Scatter(matrix_1, length_of_Partition, MPI_INT, temparray1, length_of_Partition, MPI_INT, Index_root__const, MPI_COMM_WORLD);       /////////mpi/////////
    MPI_Bcast(matrix_2, matrix_dimensions * matrix_dimensions, MPI_INT, Index_root__const, MPI_COMM_WORLD);
    MPI_Barrier(MPI_COMM_WORLD);


    ////////////////// function for matrix multiplication/////////////////////////
    int Total = 0;
#pragma omp parallel for reduction(+ : Total)       ////////////////OMP implementation////////////////
    for (int rows = 0; rows < length_of_Partition; rows++) {

        for (int cols = 0; cols < matrix_dimensions; cols++) {
            Total += temparray1[cols] * matrix_2[rows + (cols * matrix_dimensions)];
        }
        temparray2[rows] = Total;     // matrix multiplication by row, store the result in tmp2
    }
///////////////function for matrix multiplication/////////////////////////

    // populate  results to matrix 3
    MPI_Gather(temparray2, length_of_Partition, MPI_INT, matrix_3, length_of_Partition, MPI_INT, Index_root__const, MPI_COMM_WORLD);    //////////mpi///////
    MPI_Barrier(MPI_COMM_WORLD);
    ///////////////function for matrix multiplication/////////////////////////

    auto end = high_resolution_clock::now();
    auto timetaken = duration_cast<microseconds>(end - begin);
    //cout << timetaken.count() << endl;
    cout << "Time taken for MPI OMP matrix multiplication of size: " << matrix_dimensions << " by " << matrix_dimensions << "\n"
         << timetaken.count() << " microseconds" << endl;

    // FUNCTION FOR GENERATING OUTPUT AS A TEXT FILE
    ofstream outputfile;
    outputfile.open("mpiomp.txt", ios::app);
    outputfile << timetaken.count() << endl;
    outputfile.close();

    // delete allocated memory
    delete[] matrix_1, matrix_2, matrix_3, temparray1, temparray2;
    MPI_Finalize(); // finalise after deletion
    return 0;
    // end program

}