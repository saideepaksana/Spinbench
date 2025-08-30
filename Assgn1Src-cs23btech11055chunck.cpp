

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
    ts1* details = (ts1*) det;

    int chnksize = N / nrthreads;                                                            // 
    int srow = details->cn * chnksize;                                                       //
    int erow;

    if (details->cn == nrthreads - 1) erow = N;                                              //
    else erow = srow + chnksize;                                                             //

    for (int i = srow; i < erow; i++) 
    {
        vector<bool> seen(N + 1, 0);
        for (int j = 0; j < N; j++) 
        {
            int num = sudoku[i][j];
            if (num < 1 || num > N || seen[num]) 
            {
                string s1 = "Thread " + to_string(details->tn) + " checks row " + to_string(i + 1) + " and is invalid.\n";
                messagestoringforthreads[details->tn - 1].push_back(s1);                
               
                tracking[details->tn - 1] = 0;
                return nullptr;
            }

            seen[num] = 1;
        }

        string s = "Thread " + to_string(details->tn) + " checks row " + to_string(i + 1) + " and is valid.\n";
        messagestoringforthreads[details->tn - 1].push_back(s);
    }

    return nullptr;

}

void* columnchecking(void *det)
{
    ts1* details = (ts1*) det;

    int chnksize = N / ncthreads;
    int scol = details->cn * chnksize;
    int ecol;

    if (details->cn == ncthreads - 1) ecol = N;
    else ecol = scol + chnksize;

    for (int j = scol; j < ecol; j++) 
    {
        vector<bool> seen(N + 1, 0);
        for (int i = 0; i < N; i++) 
        {
            int num = sudoku[i][j];
            if (num < 1 || num > N || seen[num]) 
            {
                
                string s = "Thread " + to_string(details->tn) + " checks column " + to_string(j + 1) + " and is invalid.\n";
                messagestoringforthreads[details->tn - 1].push_back(s);

                tracking[details->tn - 1] = 0;
                return nullptr;
            }

            seen[num] = 1;

        }
        string s = "Thread " + to_string(details->tn) + " checks column " + to_string(j + 1) + " and is valid.\n";
        messagestoringforthreads[details->tn - 1].push_back(s);
    }

    return nullptr;

}

void* gridchecking(void *det)
{
    ts1* details = (ts1*) det;
    
    int n = sqrt(N);
    int chunksiz = N / ngthreads;                                                             // Chunk size.
    int sgrid = details->cn * chunksiz;
    int egrid;

    if (details->cn == ngthreads - 1) egrid = N;
    else egrid = sgrid + chunksiz;

    for (int l = sgrid; l < egrid; l++) 
    {
        vector<bool> seen(N + 1, 0);

        int srow = (l / n) * n;
        int scol = (l % n) * n;

        for (int i = srow; i < srow + n; i++) 
        {
            for (int j = scol; j < scol + n; j++) 
            {
                int num = sudoku[i][j];
                if (num < 1 || num > N || seen[num]) 
                {
                    
                    string s = "Thread " + to_string(details->tn) + " checks grid " + to_string(l + 1) + " and is invalid.\n";
                    messagestoringforthreads[details->tn - 1].push_back(s);
                    tracking[details->tn - 1] = 0;
                    return nullptr;
                }

                seen[num] = 1;
            }
        }
        string s = "Thread " + to_string(details->tn) + " checks grid " + to_string(l + 1) + " and is valid.\n";
        messagestoringforthreads[details->tn - 1].push_back(s);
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

    auto timestarts = chrono::high_resolution_clock::now();                                  // Measuring the time starts

    vector<ts1> details(K);                                                                  // Vector of thread details.
    for (int i = 0; i < K; i++)
    {
        details[i].cn = i;                                                                   // chunksiz number.
        details[i].lt = 0;                                                                   // making it 0 because it is not the last thread.
    }


    if (nrthreads > 0) details[nrthreads - 1].lt = 1;                                        // Last thread for row threads.
    if (ncthreads) details[(ncthreads + nrthreads) - 1].lt = 1;                              // Last thread for column threads.
    if (K > 0) details[K - 1].lt = 1;                                                        // Last thread for grid threads.

    for (int i = nrthreads; i < (ncthreads + nrthreads); i++) details[i].cn -= nrthreads;    // Making it to start from 0 for column threads.
    for (int i = (ncthreads+nrthreads);i < K;i++) details[i].cn -= (ncthreads + nrthreads);  // Making it to start from 0 for grid threads.

    for (int i = 0; i < K; i++) details[i].tn = i + 1;                                       // Assigning thread numbers.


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

    for (int i = 0; i < K; i++)                                                              // Putting all the messages from the vector into the output file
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