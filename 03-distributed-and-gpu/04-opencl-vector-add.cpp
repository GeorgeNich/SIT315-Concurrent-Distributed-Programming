#include <stdio.h>
#include <stdlib.h>
#include <CL/cl.h>
#include <chrono>
//#include <pthread.h>
#include <time.h>
#include <iostream>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

#define PRINT 1
#define NumberofTests 10



int length = 10000000;
int *vector1, *vector2, *vector3;
cl_mem bufV1, bufV2, bufV3; // saves the memory to buffervectors1 making them compatible with openCL

cl_device_id device_id; // saves the device id
cl_context context; //Opencli Context
cl_program program; //Opencli Program
cl_kernel kernel;   //Opencli Kernel            // The OpenCL conditions to operate builtin functions to buiuld the program
cl_command_queue queue; //Opencli Command Queue
cl_event event = NULL;  //Opencli blocking fucntion from sending memeory to host until executed

int err;

cl_device_id create_device(); // create a device based on the id
//custom function
void setup_openCL_device_context_queue_kernel(char *filename, char *kernelname);//  sets up a device with the context, command queue and kernel opencl config saved
cl_program build_program(cl_context ctx, cl_device_id dev, const char *filename); // builds opencl program context for device id
void setup_kernel_memory(); //allocates memory to the kernel
void copy_kernel_args();    // copy kernel arguements to kernel program
void clear_memory(); // frees the memory


void randomnumgen(int *&A, int size); // initialise vector with random number at index
void print(int *A, int size);




int main(int argc, char **argv)     // MAIN FUNCTION
{
    for (int i = 0; i < NumberofTests; ++i) {
        //if (argc > 1)
        //    length = atoi(argv[1]);

        randomnumgen(vector1, length); // initilise 2 vectors
        randomnumgen(vector2, length); // initilise 2 vectors
        vector3 = (int *)malloc(sizeof(int) * length); // allocate vector 3 memory

        size_t global[1] = {(size_t)length}; // defining the dimensions of the matrix. global 1 = 1dimension matrix aka vector

        //initial vector
        print(vector1, length); // prinit initial vectors 1 & 2
        print(vector2, length); // prinit initial vectors 1 & 2

        // where the execution happens
        auto begining = high_resolution_clock::now(); // start time

        //this function is used to setup the device, context, queue program and kernel -- make sure to set file name (1) and kernel name (2)
        setup_openCL_device_context_queue_kernel((char *)"./vector_ops.cl", (char *)"add_vector"); // takes file and kernel name

        //this function is used to load/copy memory and link arguments -- you will need to change this
        //for your program as this varies from one implementation to another
        setup_kernel_memory(); // setup kernel buffer and size
        copy_kernel_args(); // copy kernel arguements from host program  buffer

        //submit the kernel for execution
        clEnqueueNDRangeKernel(queue, kernel, 1, NULL, global, NULL, 0, NULL, &event); // submitting data to the kernel
        clWaitForEvents(1, &event); //listening for events for example

        //copying data from the device back to host c matrix
        clEnqueueReadBuffer(queue, bufV3, CL_TRUE, 0, length * sizeof(int), &vector3[0], 0, NULL, NULL); // read from buffer device

        //result vector
        print(vector3, length);
        // end of process

        auto end = high_resolution_clock::now(); //stop time
        auto timetaken = duration_cast<microseconds>(end - begining); //calculate time taken
        //cout << timetaken.count() << endl;
        cout << "Time taken by function: "
             << timetaken.count() << " microseconds" << endl;


        //frees memory for device, kernel, queue, etc.
        //you will need to modify this to free your own buffers
        clear_memory();
    }

}







void randomnumgen(int *&A, int size)
{
    A = (int *)malloc(sizeof(int) * size);

    for (long i = 0; i < size; i++)
    {
        A[i] = rand() % 100; // any number less than 100
    }
}

void print(int *A, int size)
{
    if (PRINT == 0)
    {
        return;
    }

    if (PRINT == 1 && size > 15)
    {
        for (long i = 0; i < 5; i++)
        {                       //rows
            printf("%d ", A[i]); // print the cell value
        }
        printf(" ..... ");
        for (long i = size - 5; i < size; i++)
        {                       //rows
            printf("%d ", A[i]); // print the last 5 cells value
        }
    }
    else
    {
        for (long i = 0; i < size; i++)
        {                       //rows
            printf("%d ", A[i]); // print the cell value
        }
    }
    printf("\n----------------------------\n");
}

void clear_memory()  // Function to control OpenCL methods to free memory
{
    //free the buffers
    clReleaseMemObject(bufV1);
    clReleaseMemObject(bufV2);
    clReleaseMemObject(bufV3);

    //free opencl objects
    clReleaseKernel(kernel);
    clReleaseCommandQueue(queue);
    clReleaseProgram(program);
    clReleaseContext(context);

    free(vector1);
    free(vector2);
    free(vector3);
}

void copy_kernel_args() //declare function to copy kernel arguments
{
    clSetKernelArg(kernel, 0, sizeof(int), (void *)&length);
    clSetKernelArg(kernel, 1, sizeof(cl_mem), (void *)&bufV1);
    clSetKernelArg(kernel, 2, sizeof(cl_mem), (void *)&bufV2);
    clSetKernelArg(kernel, 3, sizeof(cl_mem), (void *)&bufV3);

    if (err < 0)
    {
        perror("Couldn't create a kernel argument");
        printf("error = %d", err);
        exit(1);
    }
}

void setup_kernel_memory()  //declare function to setup kernel memeory
{
    bufV1 = clCreateBuffer(context, CL_MEM_READ_ONLY, length * sizeof(int), NULL, NULL);
    bufV2 = clCreateBuffer(context, CL_MEM_READ_ONLY, length * sizeof(int), NULL, NULL);
    bufV3 = clCreateBuffer(context, CL_MEM_WRITE_ONLY, length * sizeof(int), NULL, NULL);

    // Copy matrices to the GPU
    clEnqueueWriteBuffer(queue, bufV1, CL_TRUE, 0, length * sizeof(int), &vector1[0], 0, NULL, NULL);
    clEnqueueWriteBuffer(queue, bufV2, CL_TRUE, 0, length * sizeof(int), &vector2[0], 0, NULL, NULL);
    clEnqueueWriteBuffer(queue, bufV3, CL_TRUE, 0, length * sizeof(int), &vector3[0], 0, NULL, NULL);
}

void setup_openCL_device_context_queue_kernel(char *filename, char *kernelname) // queue kernel
{
    device_id = create_device();
    cl_int err;
    context = clCreateContext(NULL, 1, &device_id, NULL, NULL, &err);
    if (err < 0)
    {
        perror("Couldn't create a context");
        exit(1);
    }

    program = build_program(context, device_id, filename);
    queue = clCreateCommandQueueWithProperties(context, device_id, 0, &err);
    if (err < 0)
    {
        perror("Couldn't create a command queue");
        exit(1);
    };

    kernel = clCreateKernel(program, kernelname, &err);
    if (err < 0)
    {
        perror("Couldn't create a kernel");
        printf("error =%d", err);
        exit(1);
    };
}

cl_program build_program(cl_context ctx, cl_device_id dev, const char *filename) //build program
{

    cl_program program;
    FILE *program_handle;
    char *program_buffer, *program_log;
    size_t program_size, log_size;

    /* Read program file and place content into buffer */
    program_handle = fopen(filename, "r");
    if (program_handle == NULL)
    {
        perror("Couldn't find the program file");
        exit(1);
    }
    fseek(program_handle, 0, SEEK_END);
    program_size = ftell(program_handle);
    rewind(program_handle);
    program_buffer = (char *)malloc(program_size + 1);
    program_buffer[program_size] = '\0';
    fread(program_buffer, sizeof(char), program_size, program_handle);
    fclose(program_handle);

    /* Create program from file

    Creates a program from the source code in the add_numbers.cl file.
    Specifically, the code reads the file's content into a char array
    called program_buffer, and then calls clCreateProgramWithSource.
    */
    program = clCreateProgramWithSource(ctx, 1,
                                        (const char **)&program_buffer, &program_size, &err);
    if (err < 0)
    {
        perror("Couldn't create the program");
        exit(1);
    }
    free(program_buffer);

    /* Build program

    The fourth parameter accepts options that configure the compilation.
    These are similar to the flags used by gcc. For example, you can
    define a macro with the option -DMACRO=VALUE and turn off optimization
    with -cl-opt-disable.
    */
    err = clBuildProgram(program, 0, NULL, NULL, NULL, NULL);
    if (err < 0)
    {

        /* Find size of log and print to std output */
        clGetProgramBuildInfo(program, dev, CL_PROGRAM_BUILD_LOG,
                              0, NULL, &log_size);
        program_log = (char *)malloc(log_size + 1);
        program_log[log_size] = '\0';
        clGetProgramBuildInfo(program, dev, CL_PROGRAM_BUILD_LOG,
                              log_size + 1, program_log, NULL);
        printf("%s\n", program_log);
        free(program_log);
        exit(1);
    }

    return program;
}

cl_device_id create_device()
{

    cl_platform_id platform;
    cl_device_id dev;
    int err;

    /* Identify a platform */
    err = clGetPlatformIDs(1, &platform, NULL);
    if (err < 0)
    {
        perror("Couldn't identify a platform");
        exit(1);
    }

    // Access a device
    // GPU
    err = clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &dev, NULL);
    if (err == CL_DEVICE_NOT_FOUND)
    {
        // CPU
        err = clGetDeviceIDs(platform, CL_DEVICE_TYPE_CPU, 1, &dev, NULL);
    }
    if (err < 0)
    {
        perror("Couldn't access any devices");
        exit(1);
    }

    return dev;
}

// OpenCL .cl kernel
/*
__kernel void add_vector(const int size,
                         const __global int* v1,const __global int* v2,__global int* v3) {

    // Thread identifiers
    const int globalIndex = get_global_id(0);

    //uncomment to see the index each PE works on
    //printf("Kernel process index :(%d)\n ", globalIndex);

    v3[globalIndex] = v2[globalIndex] + v1[globalIndex]; //add the vectors
}*/
