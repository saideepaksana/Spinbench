#include <iostream> 
#include <vector>
#include <fstream>                                                                           // For file handling, input file and output file.
#include <sstream> 
#include <pthread.h>                                                                         // For creating threads, in our programs.
#include <cmath>                                                                             // For some predefined mathematical operations.

#include <chrono>                                                                            // Measures execution time of the program.
using namespace std;

vector<vector<int>> sudoku;                                                                  // Vector that stores the sudoku.
int K, N;                                                                                    // Global Varibles for number of threads & sudoku size.
int nrthreads, ncthreads, ngthreads;                                                         // Number of threads for row, column and grid.

vector<vector<string>> messagestoringforthreads;                                             // Vector that stores the messages for the threads. 

ofstream outputfile;                                                                         // Output file stream for writing the output.            

struct tdetails
{
    int id;                                                                                  // Thread ID.
    int start;                                                                               // Start index of thread.
    int step;                                                                                // Step size of thread.
    string type;                                                                             // Row, column or grid. 
}; 

struct ts1
{
    int cn;                                                                                  // chunksiz number.
    int lt;                                                                                  // Last thread.
    int tn;                                                                                  // Thread number.
};


vector<int> tracking;                                                                        // Vector that tracks threads like 0 if not running.
vector<pthread_t> threads;                                                                   // Vector that stores threads.


void* rowchecking(void *det)
{
    tdetails* details = (tdetails*) det;
    int tid = details->id;
    for (int i = tid; i < N; i += nrthreads)
     {
        vector<bool> seen(N + 1, 0);
        for (int j = 0; j < N; j++) 
        {
            int num = sudoku[i][j];
            if (num < 1 || num > N || seen[num]) 
            { 
                string s = "Thread " + to_string(tid + 1) + " checks row " + to_string(i + 1) + " and is invalid.\n";
                messagestoringforthreads[tid].push_back(s);
               
                tracking[tid] = 0;
                return nullptr;
            }
            seen[num] = 1;
        }

        string s = "Thread " + to_string(tid + 1) + " checks row " + to_string(i + 1) + " and is valid.\n";
        messagestoringforthreads[tid].push_back(s);
 
    }
    return nullptr;
}

void* columnchecking(void *det)
{
    tdetails* details = (tdetails*) det;
    int tid = details -> id;
    for (int i = tid- (K / 3); i < N; i += ncthreads)                                                                //
     {
        vector<bool> seen(N + 1, 0);
        for (int j = 0; j < N; j++)
         {
            int num = sudoku[i][j];
            if (num < 1 || num > N || seen[num]) 
            {
                string s = "Thread " + to_string(tid + 1) + " checks column " + to_string(i + 1) + " and is invalid.\n";
                messagestoringforthreads[tid].push_back(s);
             
                tracking[tid] = 0;
                return nullptr;
            }
            seen[num] = 1;
        }

        string s = "Thread " + to_string(tid + 1) + " checks column " + to_string(i + 1) + " and is valid.\n";
        messagestoringforthreads[tid].push_back(s);


    }
    return nullptr;
}

void* gridchecking(void *det)
{
    tdetails* details = (tdetails*) det;
    int tid = details -> id;
    int n = sqrt(N);

    if (n * n != N) 
    {
      
        string s1 = "Thread " + to_string(tid + 1) + " cannot check grids because N is not a perfect square.\n";
        messagestoringforthreads[tid].push_back(s1);
      
        tracking[tid] = 0;
        return nullptr;
    }

    for (int g = tid - (2 * (K / 3)); g < N; g += ngthreads)
    {
        vector<bool> seen(N + 1, 0);
        int srow = (g / n) * n;
        int scol = (g % n) * n;

        for (int i = srow; i < srow + n; i++) 
        {
            for (int j = scol; j < scol + n; j++) 
            {
                int num = sudoku[i][j];
                if (num < 1 || num > N || seen[num]) 
                {
                    string s = "Thread " + to_string(tid + 1) + " checks grid " + to_string(g + 1) + " and is invalid.\n";
                    messagestoringforthreads[tid].push_back(s);
                  
                    tracking[tid] = 0;
                    return nullptr;
                }

                seen[num] = 1;
            }
        }
     
        string s = "Thread " + to_string(tid + 1) + " checks grid " + to_string(g + 1) + " and is valid.\n";
        messagestoringforthreads[tid].push_back(s);
       
    }
    return nullptr;
}

int main()
{
    ifstream inputfile("inp.txt");                                                           // Input file stream for reading the input from the input.txt file.
    outputfile.open("output.txt");                                                           // Output file stream for writing the output to the output.txt file.

    inputfile >> K >> N;                                                                     // Assigning values from input file to number of threads and the size of the sudoku from the input file.
    messagestoringforthreads.resize(K);                                                      // Resizing messagestoringforthreads vector.


    sudoku.resize(N, vector<int>(N));                                                        // Resizing.

    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) inputfile >> sudoku[i][j];       // Noting all the N^2 numbers into vector sudoku.
    inputfile.close();   
                                                                                             
    nrthreads = K / 3;                                                                       // Number of threads for rows.
    ncthreads = K / 3;                                                                       // Number of threads for columns.
    ngthreads = K - (nrthreads + ncthreads);                                                 // We are trying to maintian approximately equal all the 3 types of threads.                                                                                                                

    tracking.resize(K, 1);                                                                   // Resizing tracking vector.   
    threads.resize(K);                                                                       // Resizing threads vector.

    auto timestarts = chrono::high_resolution_clock::now();

    vector<tdetails> details(K);                                                             // Vector of thread details.
    for (int i = 0; i < K; i++)
    {
        details[i].id = i;                                                                   // making it 0 because it is not the last thread.
    }

    for (int i = 0; i < nrthreads; i++) 
    {
        pthread_create(&threads[i], nullptr, &rowchecking, &details[i]);
    }
    for (int i = nrthreads; i < (ncthreads + nrthreads); i++) 
    {
        pthread_create(&threads[i], nullptr, &columnchecking, &details[i]);
    }
    for (int i = (ncthreads + nrthreads); i < K; i++) 
    {
        pthread_create(&threads[i], nullptr, &gridchecking, &details[i]);
    }

    for (int i = 0; i < K; i++) 
    {
        pthread_join(threads[i], nullptr);
    }

    bool valid = 1;                                                                          // Flag to check if the sudoku is valid or not.
    for(int i = 0; i < K; i++)
    {
        if (tracking[i] == 0)
        {
            valid = 0;
            break;
        }
    }

    for (int i = 0; i < K; i++)
    {
        for (int j = 0; j < messagestoringforthreads[i].size(); j++) outputfile << messagestoringforthreads[i][j];
    }
    
    outputfile << " " << endl;

    if (valid) outputfile << "Sudoku is valid\n";                                            // If the sudoku is valid.
    else outputfile << "Sudoku is invalid\n";                                                // If the sudoku is invalid.

    auto timends = chrono::high_resolution_clock::now();                                     // Time measurement ends.
    chrono::duration<double> timedur = timends - timestarts;                                 // Storing the time value in timedur variable.

    outputfile << "Execution time: " << timedur.count() * 1e6 << " microseconds.\n";         // Storing the time duration in microseconds into the output file.
    
    outputfile.close();
    return 0;
}