#include <chrono>
#include <pthread.h>
#include <time.h>
#include <iostream>
#include <cstdlib>

using namespace std;
using namespace std::chrono;
#define NumberofTests 10
#define NumberofThreads 6

void randomvectorinserter(int *vector, int size)
{
    for (int i = 0; i < size; i++)
    {
        // give each element at the index within the vector a random number
        vector[i] = rand() % 100;
    }
}

struct addingTask  //addingtask struct
{
    int *vector1, *vector2, *vector3;
    int start;
    int end;
};

void* VectorAddition(void *args) // vector addition struct
{
    addingTask *task = (addingTask*)args;
    //for the identifed partition, add v1 and v2 and store the result in v3
    for (int i = task->start; i < task->end; i++)
    {
        task->vector3[i] = task->vector1[i] + task->vector2[i];
    }
    return NULL;
}

int main()
{
    unsigned long length = 10000000;
    cout << "Pthread Parralel vector addition with length = " << length << endl;
    // iteration loop
    for (int i = 0; i < NumberofTests; i++)
    {
        srand((unsigned)time(0));

        int *vector1, *vector2, *vector3;

        //get memory in the heap for 3 vectors
        vector1 = (int*)malloc(length * sizeof(int));
        vector2 = (int*)malloc(length * sizeof(int));
        vector3 = (int*)malloc(length * sizeof(int));

        // randomize vectors 1 and 2 to save time and repetition
        randomvectorinserter(vector1, length);
        randomvectorinserter(vector2, length);

        //store the start time
        auto begining = high_resolution_clock::now();

        pthread_t thread_pool[NumberofThreads];

        int sizeofParition = length / NumberofThreads;

        for(int i = 0; i < NumberofThreads; i++)
        {
            addingTask *taskallocation = (addingTask*)malloc(sizeof(addingTask));

            taskallocation->vector1 = vector1;
            taskallocation->vector2 = vector2;
            taskallocation->vector3 = vector3;

            taskallocation->start = i * sizeofParition;
            taskallocation->end = taskallocation->start + sizeofParition - 1;

            pthread_create(&thread_pool[i], NULL, VectorAddition, (void *) taskallocation);
        }

        for (int i = 0; i < NumberofThreads; i++)
        {
            pthread_join(thread_pool[i], NULL);
        }
        auto end = high_resolution_clock::now();
        auto timetaken = duration_cast<microseconds>(end - begining);
        //cout << timetaken.count() << endl;
        cout << "Time taken by function: "
             << timetaken.count() << " microseconds" << endl;
    }
    return 0;
}

