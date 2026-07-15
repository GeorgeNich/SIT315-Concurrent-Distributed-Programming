//OMP matrix multiplication
#include <iostream>
#include <chrono>
#include <cstdlib>
#include <time.h>
#include <fstream>
//  #include <pthread.h>
#include <omp.h>

using namespace std::chrono;
using namespace std;

#define Size 300
#define Iterations 100
#define NumberofThreads 4

///////////////////////// FUNCTIONS /////////////////////////
// populate a matrix using RAND and 2 nested forloops
int** populatematrixrandomvalues()
{
    int** random_MATRIX = new int*[Size];
    for (int rows = 0; rows < Size; rows++)
    {
        random_MATRIX[rows] = new int[Size];
        for (int cols = 0; cols < Size; cols++)
        {
            random_MATRIX[rows][cols] = rand() % 100;
        }
    }

    return random_MATRIX;
}

// Create empty matrix
int** createMatrix() //best for use for vector3
{
    int** created_MATRIX = new int*[Size];
    for (int rows = 0; rows < Size; rows++) // iterate rows
    {
        created_MATRIX[rows] = new int[Size];
        for (int cols = 0; cols < Size; cols++) // iterate cols
        {
            created_MATRIX[rows][cols] = 0; // fill each element at index with 0
        }
    }
    return created_MATRIX;
}

///////////////////////// FUNCTIONS /////////////////////////

////////////// MAIN FUNCTION //////////////
int main()
{
    srand((unsigned)time(0)); //initilise the seed of srand

    omp_set_num_threads(NumberofThreads);// set omp number of threads

    for (int i = 0; i < Iterations ; i++) { // iteration loop

        int **matrix1 = populatematrixrandomvalues();     //populate matrix a and b
        int **matrix2 = populatematrixrandomvalues(); //populate matrix a and b

        int **matrix3 = createMatrix();    // create empty matrix c

        auto begin = high_resolution_clock::now(); // get starting time

        //////////////// function for matrix multiplication/////////////////////////
        /// reconfiqured omp to feature collapse with omp library
#pragma omp parallel for collapse(3)
        for (int rows = 0; rows < Size; rows++){
            for (int cols = 0; cols < Size; cols++){
                for (int element = 0; element < Size; element++){
                    matrix3[rows][cols] += matrix1[rows][element] * matrix2[element][cols];
                }}}
//#pragma omp barrier
        /////////////function for matrix multiplication/////////////////////////

        ///////////////Calculate the time/////////////////////////
        auto end = high_resolution_clock::now();
        auto timetaken = duration_cast<microseconds>(end - begin);
        //cout << timetaken.count() << endl;
        cout << "Time taken for OMP matrix multiplication of size: " << Size << " by " << Size << "\n"
             << timetaken.count() << " microseconds" << endl;

        // GENERATE TEXT FILE
        ofstream outputfile;
        outputfile.open("OpenCl_OMP_parallel.txt", ios::app);
        outputfile << timetaken.count() << endl;
        outputfile.close();

    }

    return 0;

}
