//sequential matrix multiplication
#include <iostream>
#include <chrono>
#include <cstdlib>
#include <time.h>
#include <fstream>

using namespace std::chrono;
using namespace std;

#define Size 200
#define Iterations 100

///////////////////////// FUNCTIONS /////////////////////////
// populate a matrix using srand and 2 nested forloops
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
    for (int rows = 0; rows < Size; rows++) // fill down the rows first
    {
        created_MATRIX[rows] = new int[Size];
        for (int cols = 0; cols < Size; cols++) // then fill the cols
        {
            created_MATRIX[rows][cols] = 0;
        }
    }
    return created_MATRIX;
}
///////////////////////// FUNCTIONS /////////////////////////

////////////// MAIN FUNCTION //////////////
int main()
{
    srand((unsigned)time(0)); //initilise the seed of srand

    for (int i = 0; i < Iterations ; i++) { // forloop to run the program 100 times as per iteration value

        int **matrix1 = populatematrixrandomvalues();     //populate matrix a and b
        int **matrix2 = populatematrixrandomvalues(); //populate matrix a and b

        int **matrix3 = createMatrix();    // create empty matrix c

        auto begin = high_resolution_clock::now(); // get starting time

        ////////////////// function for matrix multiplication/////////////////////////

        for (int rows = 0; rows < Size; rows++){
            for (int cols = 0; cols < Size; cols++){
                for (int element = 0; element < Size; element++){

                    matrix3[rows][cols] += matrix1[rows][element] * matrix2[element][cols];
                }
            }
        }
        ///////////////function for matrix multiplication/////////////////////////

        auto end = high_resolution_clock::now();
        auto timetaken = duration_cast<microseconds>(end - begin);
        //cout << timetaken.count() << endl;
        cout << "Time taken for sequential matrix multiplication of size: " << Size << " by " << Size << "\n"
             << timetaken.count() << " microseconds" << endl;

        // GENERATE TEXT FILE
        ofstream outputfile;
        outputfile.open("sequential.txt", ios::app);
        outputfile << timetaken.count() << endl;
        outputfile.close();
    }
    return 0;
}


