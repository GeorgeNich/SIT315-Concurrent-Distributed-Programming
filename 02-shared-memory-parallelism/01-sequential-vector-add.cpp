#include <iostream>
#include <chrono>
#include <cstdlib>
#include <time.h>

using namespace std::chrono;
using namespace std;

int Total_Iterations = 10;

void randomvectornumbergen(int vector[], int length)
{
    for (int index = 0; index < length; index++)
    {
        //each vector has a randonm int at each index
        vector[index] = rand() % 100;
    }
}

int main() {
    // setup the length and vectors for memory allocation
    unsigned long length = 10000000;
    srand(time(0));
    int *vector1, *vector2, *vector3;
    //allocate memory
    vector1 = (int *) malloc(length * sizeof(int *));
    vector2 = (int *) malloc(length * sizeof(int *));
    vector3 = (int *) malloc(length * sizeof(int *));
    cout << "Sequential Vector Length "
         << length << endl;
/// forloop for iterations
    for (int i = 0; i < Total_Iterations; i++) {

        randomvectornumbergen(vector1, length);
        randomvectornumbergen(vector2, length);

        auto start = high_resolution_clock::now(); // start

        //add each of the vectors to vector 3
        for (int i = 0; i < length; i++) {
            vector3[i] = vector1[i] + vector2[i];   //solve
        }
        auto end = high_resolution_clock::now(); // end
        //calculate timetaken
        auto timetaken = duration_cast<microseconds>(end - start);
        cout << "Time taken by Sequential vector addition: "
             << timetaken.count() << " microseconds" << endl;
    }
    return 0;

}