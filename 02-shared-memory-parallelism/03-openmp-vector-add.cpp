#include <chrono>
// #include <pthread.h>
#include <time.h>
#include <iostream>
#include <cstdlib>
#include <omp.h>
using namespace std;
using namespace std::chrono;

const int TOTAL_ITERATIONS = 10; // total iterations
const int REQUIRED_THREADS = 6; // threads


void randomvectorinserter(int *vector, int length)
{
    for (int index = 0; index < length; index++)
    {
        // give each element at the index within the vector a random number
        vector[index] = rand() % 100;
    }
}

int main() // main
{
    unsigned long length = 10000000;
    cout << "The Resulting values of our Open MP parallel OMP vector addition are as follows " << endl;
    //Iterating forloop
    for (int index = 0; index < TOTAL_ITERATIONS; index++)
    {
        srand((unsigned)time(0));
        int *vector1, *vector2, *vector3;
        //get memory in the heap for 3 vectors
        vector1 = (int*)malloc(length * sizeof(int));
        vector2 = (int*)malloc(length * sizeof(int));
        vector3 = (int*)malloc(length * sizeof(int));

        // randomize vector 1 and 2 to save time and repetition
        randomvectorinserter(vector1, length);
        randomvectorinserter(vector2, length);

        //store the start time
        auto begin = high_resolution_clock::now(); //start
        auto SUM = 0;

        // initialise pragma threading for openMP

#pragma omp parallel shared(vector1, vector2, vector3, SUM) private(length) num_threads(REQUIRED_THREADS) default(none)
        {
            int value = 0;
#pragma omp (private value) for schedule(static)
            for (int position = 0; position < length; position++)
            {
                vector3[position] = vector1[position] + vector2[position];
                value += vector3[position];
            }
#pragma omp critical // will only be exectured one thread at a time, good to time conditions
            {
                SUM += value;
            }
        }
#pragma omp barrier

        auto end = high_resolution_clock::now(); //end
        auto timetaken = duration_cast<microseconds>(end - begin);
        cout << "The time used by OpenMP to add up all the vectors is: "
             << timetaken.count() << " microseconds" << endl
             << "The sum of all the numbers added are: "
             << SUM << endl;
    }// end of iteration loop
    return 0;
}

// cout << timetaken.count() << endl;