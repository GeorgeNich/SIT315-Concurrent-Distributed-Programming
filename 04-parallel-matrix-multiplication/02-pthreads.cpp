//parallel pthread matrix multiplication
#include <iostream>
#include <chrono>
#include <cstdlib>
#include <time.h>
#include <fstream>
#include <pthread.h>

using namespace std::chrono;
using namespace std;

#define Size 200
#define Iterations 100
#define NumberofThreads 4

///////////////////////// FUNCTIONS /////////////////////////
// populate a matrix using sran and 2 nested forloops
int** populatematrixrandomvalues()
{
    int** random_MATRIX = new int*[Size];
    for (int rows = 0; rows < Size; rows++) // fill down the rows first
    {
        random_MATRIX[rows] = new int[Size];
        for (int cols = 0; cols < Size; cols++) // then fill the cols
        {
            random_MATRIX[rows][cols] = rand() % 100; // 1 to 100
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
struct Matrix_Multiplication_Struct       //// need to add struct for pthreads
{
    int first_row, last_row, first_col, last_col;
    int **matrix1;
    int **matrix2;
    int **matrix3;
};

void* Matrix_Multiplication(void* args)    ///////// parallelised the multiply function, removed from main
{
    Matrix_Multiplication_Struct *Multiplication_operation = (Matrix_Multiplication_Struct*)args;

    for (int rows = Multiplication_operation->first_row; rows < Multiplication_operation->last_row; rows++)
    {
        for (int cols = Multiplication_operation->first_col; cols < Multiplication_operation->last_col; cols++) // theory behind setting up the vector elements
        {
            for (int element = 0; element < Size / 2; element++)
            {
                Multiplication_operation->matrix3[rows][cols] += Multiplication_operation->matrix1[rows][element] * Multiplication_operation->matrix2[element][cols];
            }
        }
    }

    return 0;
}

///////////////////////// FUNCTIONS /////////////////////////

////////////// MAIN FUNCTION //////////////
int main()
{
    srand((unsigned)time(0)); //initilise the seed of srand

    for (int i = 0; i < Iterations ; i++) { // forloop to run the program 10 times as per iteration value

        int **matrix1 = populatematrixrandomvalues();     //populate matrix a and b
        int **matrix2 = populatematrixrandomvalues(); //populate matrix a and b

        int **matrix3 = createMatrix();    // create empty matrix c

        auto begin = high_resolution_clock::now(); // get starting time

        ////////////////// function for matrix multiplication/////////////////////////

        Matrix_Multiplication_Struct *operations[NumberofThreads];
        ///////////////function for matrix multiplication/////////////////////////

        //////////////// Pthread Operations /////////////////////
// commence memory allocation for each operation based on the amount of threads
        for (int thread = 0; thread < NumberofThreads; thread++)
        {
            operations[thread] = (Matrix_Multiplication_Struct*)malloc(sizeof(Matrix_Multiplication_Struct));
            operations[thread]->matrix1 = matrix1;
            operations[thread]->matrix2 = matrix2;
            operations[thread]->matrix3 = matrix3;
        }

        // 0,0
        operations[0]->first_row = 0;
        operations[0]->last_row = Size / 2;
        operations[0]->first_col = 0;
        operations[0]->last_col = Size / 2;

        // 0,1
        operations[1]->first_row = 0;
        operations[1]->last_row = Size / 2;
        operations[1]->first_col = Size / 2;
        operations[1]->last_col = Size;

        // 1,0
        operations[2]->first_row = Size / 2;
        operations[2]->last_row = Size;
        operations[2]->first_col = 0;
        operations[2]->last_col = Size / 2;

        // 1,1
        operations[3]->first_row = Size / 2;
        operations[3]->last_row = Size;
        operations[3]->first_col = Size / 2;
        operations[3]->last_col = Size;

        // create a thhread for each aspect of the formula
        pthread_t thread_pool[NumberofThreads];
        for (int index = 0; index < NumberofThreads; index++)
        {
            pthread_create(&thread_pool[index], nullptr, Matrix_Multiplication, (void *) operations[index]);
        }

        // point the threads back to their pool once finished to free up memory
        for (int index = 0; index < NumberofThreads; index++) // based on thread pool
        {
            pthread_join(thread_pool[index], nullptr);
        }
        //////////////// Pthread Operations /////////////////////

        ///////////////Calculate the time/////////////////////////
        auto end = high_resolution_clock::now();
        auto timetaken = duration_cast<microseconds>(end - begin);
        //cout << timetaken.count() << endl;
        cout << "Time taken for PThread parallel matrix multiplication of size: " << Size << " by " << Size << "\n"
             << timetaken.count() << " microseconds" << endl;

        // GENERATE TEXT FILE
        ofstream outputfile;
        outputfile.open("pthread_parallel.txt", ios::app);
        outputfile << timetaken.count() << endl;
        outputfile.close();

    }

    return 0;

}