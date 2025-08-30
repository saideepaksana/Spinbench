// This assignment aims to design a multithreaded program to determine whether a solution to
// a Sudoku puzzle is valid through a Dynamic multi-threaded mechanism in C++.
// Bounded CAS based lock is used in this program.

#include <iostream>  
#include <vector>
#include <fstream>                                                                           // For file handling, input file and output file.
#include <sstream> 
#include <pthread.h>                                                                         // For creating threads, in our programs.
#include <cmath>                                                                             // For some predefined mathematical operations.
#include <chrono>                                                                            // Measures execution time of the program.
#include <atomic>
#include <sched.h>                                                                           // For sched_yield in bounded CAS.
#include <string>
#include <algorithm>                                                                         // For calculating max, sorting and many....

using namespace std;
using namespace std::chrono;

#define MAX_SPINS 100                                                                        // Maximum spins before yielding in bounded CAS


steady_clock::time_point globalStart;                                                        // Global start time for the program.


struct entrylog                                                                              // Structure that stores the log messages.                          
{
    long long timestamp;                                                                     // Raw timestamp in microseconds (offset from globalStart)
    string message;                                                                          // Formatted log message
};

const long long SCALE = 10000;                                                               // Scaling factor: 1 minute per 10,000 microseconds.


string formatTime(long long microsec)                                                        // Function that helps to print the time in hours   
{
    long long totalMinutes = microsec / SCALE;
    int baseHour = 10;
    int hour = baseHour + (totalMinutes / 60);
    int minute = totalMinutes % 60;
    string m = (minute < 10) ? ("0" + to_string(minute)) : to_string(minute);
    return to_string(hour) + ":" + m + " hrs";
}

string Timestamp()                                                                          // Function that returns the timestamp.
{
    steady_clock::time_point now = steady_clock::now();
    microseconds us = duration_cast<microseconds>(now - globalStart);
    return formatTime(us.count());
}

vector<vector<int>> sudoku;                                                                  // Vector that stores the sudoku.
int K, N, taskInc;                                                                           // Global Varibles for number of threads & sudoku size and taskInc is how many tasks a thread picks at once.
int totaltasks;                                                                              // Total number of tasks i.e., 3N.

int sharedcounter = 0;                                                                       // Shared counter for the threads.

atomic<bool> validsudoku(true);                                                              // Atomic boolean variable to check the validity of sudoku if not early terminaion.


atomic<bool> casLock(false);                                                                 // Bounded CAS based lock variable.

vector<vector<entrylog>> messagestoringforthreads;                                           // Vector that stores the messages for the threads. 

ofstream outputfile;                                                                         // Output file stream for writing the output.

struct threadtimes
{
    vector<double> entrywait;                                                                // Vector that stores the entry wait time for each thread.
    vector<double> csholding;                                                                // Vector that stores the critical section holding time for each thread.
};

vector<threadtimes> threadtimedetails;                                                       // Vector that stores the thread statistics.

struct threadinfo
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

void* dynamicvalidation(void* arg)
{
    threadinfo* info = (threadinfo*) arg;                                                    // Typecasting the argument to threadinfo type.
    int ident = info->id;                                                                      // Start index of thread.

    while (true)                                                                             // Infinite loop until the sudoku is valid or all the tasks are completed.
    {
        if(!validsudoku.load()) break;                                                       // If the sudoku is invalid, break.

        steady_clock::time_point treq = steady_clock::now();                                 // 
        {
            long long ts = duration_cast<microseconds>(treq - globalStart).count();
            string message = "Thread " + to_string(ident) + " requests to enter CS at " + formatTime(ts);
            messagestoringforthreads[ident - 1].push_back({ts, message});
        }

        
        int spins = 0;
        while(true) 
        {                                                                        // Busy waiting loop to acquire the lock using bounded CAS.
            bool expected = false;
            if(casLock.compare_exchange_strong(expected, true, memory_order_acquire)) break;
            spins++;
            if(spins > MAX_SPINS) 
            {
                spins = 0;
                sched_yield();                                                                 // Yield the processor after MAX_SPINS unsuccessful attempts.
            }
        }

        steady_clock::time_point tentry = steady_clock::now();                                  // Entering the critical section.
        {
            long long ts = duration_cast<microseconds>(tentry - globalStart).count();
            string message = "Thread " + to_string(ident) + " enters CS at " + formatTime(ts);
            messagestoringforthreads[ident - 1].push_back({ts, message});
        }

        double entrywait = duration_cast<microseconds>(tentry - treq).count();
        threadtimedetails[ident - 1].entrywait.push_back(entrywait);

        int current = sharedcounter;                                                            // Critical section starts.
        if (current >= totaltasks)                                                              // If all the tasks are completed, break.
        {
            steady_clock::time_point texit = steady_clock::now();
            {
                long long ts = duration_cast<microseconds>(texit - globalStart).count();
                string message = "Thread " + to_string(ident) + " leaves CS at " + formatTime(ts);
                messagestoringforthreads[ident - 1].push_back({ts, message});
            }
            
            double cshold = duration_cast<microseconds>(texit - tentry).count();
            threadtimedetails[ident - 1].csholding.push_back(cshold);
            casLock.store(false, memory_order_release);                                        // Release the bounded CAS lock.
            break;
        }

        int next = min(current + taskInc, totaltasks);                                         // Next task to be taken by the thread, if it is greater than totaltasks, then it is totaltasks.
        {
            long long ts = duration_cast<microseconds>(steady_clock::now() - globalStart).count();
            string message = "Thread " + to_string(ident) + " increments counter C from " + to_string(current) + " to " + to_string(next) + " at " + formatTime(ts);
            messagestoringforthreads[ident - 1].push_back({ts, message});
        }
       
        sharedcounter = next;                                                                  // Incrementing the shared counter.

        steady_clock::time_point texit = steady_clock::now();
        double cshold = duration_cast<microseconds>(texit - tentry).count();
        threadtimedetails[ident - 1].csholding.push_back(cshold);

        {
            long long ts = duration_cast<microseconds>(texit - globalStart).count();
            string message = "Thread " + to_string(ident) + " leaves CS at " + formatTime(ts);
            messagestoringforthreads[ident - 1].push_back({ts, message});
        }
        
        casLock.store(false, memory_order_release);                                          // Release the bounded CAS lock.
        
        for (int t = current; t < next; t++)                                                 // Processing the tasks that need to be done.
        {
            if (!validsudoku.load()) break;                                                  // If the sudoku is invalid, break.

            if (t < N)                                                                       // Row checking task.
            {
                int rowindex = t;
                steady_clock::time_point tgrab = steady_clock::now();
                {
                    long long ts = duration_cast<microseconds>(tgrab - globalStart).count();
                    string message = "Thread " + to_string(ident) + " grabs row " + to_string(rowindex + 1) + " at " + formatTime(ts);
                    messagestoringforthreads[ident - 1].push_back({ts, message});
                }
                vector<bool> seen(N + 1, false);                                             // Vector that stores the numbers that are seen for row checking.
                bool validtask = true;                                                       // Boolean variable to check if the task is valid or not.
                for (int j = 0; j < N; j++)
                {
                    int num = sudoku[rowindex][j];
                    if (num < 1 || num > N || seen[num])
                    {
                        validtask = false;
                        break;
                    }
                    seen[num] = true;
                }
                steady_clock::time_point tcomplete = steady_clock::now();                    // Completing the task.
                if (!validtask)
                {
                    long long ts = duration_cast<microseconds>(tcomplete - globalStart).count();
                    string message = "Thread " + to_string(ident) + " completes checking of row " + to_string(rowindex + 1) + " at " + formatTime(ts) + " and finds it invalid.";
                    messagestoringforthreads[ident - 1].push_back({ts, message});
                    validsudoku.store(false);
                    break;
                }
                else
                {
                    long long ts = duration_cast<microseconds>(tcomplete - globalStart).count();
                    string message = "Thread " + to_string(ident) + " completes checking of row " + to_string(rowindex + 1) + " at " + formatTime(ts) + " and finds it valid.";
                    messagestoringforthreads[ident - 1].push_back({ts, message});
                }
            }
            
            else if (t < 2 * N)                                                              // Column checking task.
            {
                int colindex = t - N;
                steady_clock::time_point tgrab = steady_clock::now();
                {
                    long long ts = duration_cast<microseconds>(tgrab - globalStart).count();
                    string message = "Thread " + to_string(ident) + " grabs column " + to_string(colindex + 1) + " at " + formatTime(ts);
                    messagestoringforthreads[ident - 1].push_back({ts, message});
                }
                vector<bool> seen(N + 1, false);                                             // Vector that stores the numbers that are seen for column checking.
                bool validtask = true;                                                       // Boolean variable to check if the task is valid or not.
                for (int i = 0; i < N; i++)
                {
                    int num = sudoku[i][colindex];
                    if (num < 1 || num > N || seen[num])
                    {
                        validtask = false;
                        break;
                    }
                    seen[num] = true;
                }
                steady_clock::time_point tcomplete = steady_clock::now();                   // Completing the task.     
                {
                    long long ts = duration_cast<microseconds>(tcomplete - globalStart).count();        
                    if (!validtask)
                    {
                        string message = "Thread " + to_string(ident) + " completes checking of column " + to_string(colindex + 1) + " at " + formatTime(ts) + " and finds it invalid.";
                        messagestoringforthreads[ident - 1].push_back({ts, message});
                        validsudoku.store(false);
                        break;
                    }
                    else
                    {
                        string message = "Thread " + to_string(ident) + " completes checking of column " + to_string(colindex + 1) + " at " + formatTime(ts) + " and finds it valid.";
                        messagestoringforthreads[ident - 1].push_back({ts, message});
                    }
                }
            }
            else                                                                             // Grid checking task.
            {
                int gridindex = t - 2 * N;
                int n = sqrt(N);
                int srow = (gridindex / n) * n;
                int scol = (gridindex % n) * n;
                
                steady_clock::time_point tgrab = steady_clock::now();
                {
                    long long ts = duration_cast<microseconds>(tgrab - globalStart).count();
                    string message = "Thread " + to_string(ident) + " grabs grid " + to_string(gridindex + 1) + " at " + formatTime(ts);
                    messagestoringforthreads[ident - 1].push_back({ts, message});
                }
                
                vector<bool> seen(N + 1, false);                                             // Vector that stores the numbers that are seen for grid checking.
                bool validtask = true;                                                       // Boolean variable to check if the task is valid or not.
                for (int i = srow; i < srow + n; i++)
                {
                    for (int j = scol; j < scol + n; j++)
                    {
                        int num = sudoku[i][j];
                        if (num < 1 || num > N || seen[num])
                        {
                            validtask = false;
                            break;
                        }
                        seen[num] = true;
                    }
                    if (!validtask) break;
                }
                steady_clock::time_point tcomplete = steady_clock::now();                   // Completing the task.
                {
                    long long ts = duration_cast<microseconds>(tcomplete - globalStart).count();
                    if (!validtask)
                    {
                        string message = "Thread " + to_string(ident) + " completes checking of grid " + to_string(gridindex + 1) + " at " + formatTime(ts) + " and finds it invalid.";
                        messagestoringforthreads[ident - 1].push_back({ts, message});
                        validsudoku.store(false);
                        break;
                    }
                    else
                    {
                        string message = "Thread " + to_string(ident) + " completes checking of grid " + to_string(gridindex + 1) + " at " + formatTime(ts) + " and finds it valid.";
                        messagestoringforthreads[ident - 1].push_back({ts, message});
                    }
                }
            }
        }
        if (!validsudoku.load()) break;                                                      // If the sudoku is invalid, break.
    }
    return nullptr;
}

int main()
{
    ifstream inputfile("inp.txt");                                                           // Input file stream for reading the input from the input.txt file.
    
    if (!inputfile)                                                                          // If the input file is not opened, then print the error message and return 1.
    {
        cerr << "Error in opening the file input.txt" << endl;
        return 1;
    }
    
    inputfile >> K >> N >> taskInc;                                                          // Assigning values from input file to number of threads and the size of the sudoku from the input file.
    totaltasks = 3 * N;                                                                      // Total number of tasks are 3 * N.
    
    messagestoringforthreads.resize(K);                                                      // Resizing messagestoringforthreads vector.
    threadtimedetails.resize(K);                                                             // Resizing threadtimedetails vector.
    
    sudoku.resize(N, vector<int>(N));                                                        // Resizing.
    
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) inputfile >> sudoku[i][j];       // Noting all the N^2 numbers into vector sudoku.
    
    inputfile.close();
    
    vector<pthread_t> threads(K);                                                            // Vector that stores the thread information.
    vector<threadinfo> threadinfovec(K);                                                     // Vector that stores the thread information.
    globalStart = steady_clock::now();                                                       // Start time of the program.
    
    for (int i = 0; i < K; i++)
    {
        threadinfovec[i].id = i + 1;
        if (pthread_create(&threads[i], nullptr, dynamicvalidation, &threadinfovec[i]))
        {
            cerr << "Error in creating thread " << i + 1 << endl;
            return 1;
        }
    }
    
    for (int i = 0; i < K; i++) pthread_join(threads[i], nullptr);                           // Waiting for all the threads to finish.
    
    steady_clock::time_point globalEnd = steady_clock::now();                                // End time of the program.
    
    double totalTime = duration_cast<microseconds>(globalEnd - globalStart).count();         // Total time taken by the program.
    double sentry = 0, shold = 0;                                                        // Sum of entry wait times and critical section holding times.
    
    int centry = 0, chold = 0;                                                       // Count of entry wait times and critical section holding times.
    double wentry = 0, whold = 0;                                                    // Worst entry wait time and critical section holding time.
    
    for (int i = 0; i < K; i++)
    {
        for (int j = 0; j < threadtimedetails[i].entrywait.size(); j++)
        {
            sentry += threadtimedetails[i].entrywait[j];
            centry++;
            wentry = max(wentry, threadtimedetails[i].entrywait[j]);
        }
        
        for (int j = 0; j < threadtimedetails[i].csholding.size(); j++)
        {
            shold += threadtimedetails[i].csholding[j];
            chold++;
            whold = max(whold, threadtimedetails[i].csholding[j]);
        }
    }
    
    double avgEntry;
    double avgHold;
    
    if (centry != 0) avgEntry = sentry / centry;                                   // Average entry wait time.
    else avgEntry = 0;
    
    if (chold != 0) avgHold = shold / chold;                                       // Average critical section holding time.
    else avgHold = 0;
    
    vector<entrylog> allLogs;
    for (int i = 0; i < K; i++)                                                     // Storing all the messages of the threads in allLogs vector.
    {
        for (int j = 0; j < messagestoringforthreads[i].size(); j++)
        {
            allLogs.push_back(messagestoringforthreads[i][j]);
        }
    }

    sort(allLogs.begin(), allLogs.end(), [](const entrylog &a, const entrylog &b) { return a.timestamp < b.timestamp; });
    
    outputfile.open("output.txt");                                                           // Output file stream for writing the output to the output.txt file.
    
    for (int i = 0; i < allLogs.size(); i++) outputfile << allLogs[i].message << endl;

    outputfile << endl;
    
    if (validsudoku.load()) outputfile << "Sudoku is valid.\n";                              // If the sudoku is valid, print the message.
    else outputfile << "Sudoku is invalid.\n";                                               // If the sudoku is invalid, print the message.
    
    outputfile << "Total time taken: " << totalTime << " microseconds.\n";                                         // Total time taken by the program.
    
    outputfile << "Average time taken by a thread to enter the CS: " << avgEntry << " microseconds.\n";            // Average time taken by a thread to enter the critical section.
    outputfile << "Average time taken by a thread to hold the CS: " << avgHold << " microseconds.\n";              // Average time taken by a thread to hold the critical section.
    outputfile << "Worst-case time taken by a thread to enter the CS: " << wentry << " microseconds.\n";       // Worst-case time taken by a thread to enter the critical section.
    outputfile << "Worst-case time taken by a thread to hold the CS: " << whold << " microseconds.\n";         // Worst-case time taken by a thread to hold the critical section.
    
    outputfile.close();                                                                      // Closing the output file.
    
    return 0;
}
