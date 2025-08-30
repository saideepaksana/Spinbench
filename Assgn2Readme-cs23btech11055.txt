# Usage details of Dynamic Multi-threaded Sudoku Validator  

This assignment aims to design a multithreaded program in C++ to determine whether a solution to a Sudoku puzzle is valid using a dynamic multi-threaded mechanism. The validation checks that:
- **Each row** contains unique values from 1 to N.
- **Each column** contains unique values from 1 to N.
- **Each n×n sub-grid** (with N = n²) contains unique values from 1 to N.

Unlike the previous assignment (static task allocation), here each thread dynamically picks a part of the matrix to validate by incrementing a shared counter `C` by `taskInc`. Threads use different mutual exclusion algorithms (TAS, CAS, and Bounded CAS) to safely increment `C`. The program also supports early termination if any thread detects an invalid segment of the Sudoku.

---

## File Structure

The directory should contain the following files:

1. **Assgn2Src-cs23btech11055boundedCAS.cpp** – Implements the dynamic validation using the **Bounded CAS** mechanism.
2. **Assgn2Src-cs23btech11055CAS.cpp** – Implements the dynamic validation using the **CAS** mechanism.
3. **Assgn2Src-cs23btech11055TAS.cpp** – Implements the dynamic validation using the **TAS** mechanism.
4. **Assgn2Src-cs23btech11055sequential.cpp** – Implements the **Sequential** validation method.
5. **inp.txt** – Contains the input Sudoku matrix and configuration parameters.

## Input File Format

The input file (`inp.txt`) should be structured as follows:
- **First Line:** Three integers separated by spaces:  
  - `K`: Number of threads  
  - `N`: Dimension of the Sudoku (N×N)  
  - `taskInc`: Number of tasks a thread picks at once
- **Next N Lines:** The Sudoku matrix, where each line has N space-separated values.

### Example (`inp.txt`):
8 16 4
1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
5 6 7 8 9 10 11 12 13 14 15 16 1 2 3 4
9 10 11 12 13 14 15 16 1 2 3 4 5 6 7 8
13 14 15 16 1 2 3 4 5 6 7 8 9 10 11 12
2 1 4 3 6 5 8 7 10 9 12 11 14 13 16 15
6 5 8 7 10 9 12 11 14 13 16 15 2 1 4 3
10 9 12 11 14 13 16 15 2 1 4 3 6 5 8 7
14 13 16 15 2 1 4 3 6 5 8 7 10 9 12 11
3 4 1 2 7 8 5 6 11 12 9 10 15 16 13 14
7 8 5 6 11 12 9 10 15 16 13 14 3 4 1 2
11 12 9 10 15 16 13 14 3 4 1 2 7 8 5 6
15 16 13 14 3 4 1 2 7 8 5 6 11 12 9 10
4 3 2 1 8 7 6 5 12 11 10 9 16 15 14 13
8 7 6 5 12 11 10 9 16 15 14 13 4 3 2 1
12 11 10 9 16 15 14 13 4 3 2 1 8 7 6 5
16 15 14 13 4 3 2 1 8 7 6 5 12 11 10 9

## Compilation Instructions

### Requirements
- **Compiler**: `g++`
- **OS**: Any OS that supports `pthreads`.

### Compilation
To compile the programs, use the following commands in the terminal.

# Compile the TAS
g++ Assgn2Src-cs23btech11055TAS.cpp -o TAS -pthread

# Compile the CAS 
g++ Assgn2Src-cs23btech11055CAS.cpp -o CAS -pthread

# Compile the boundedCAS
g++ Assgn2Src-cs23btech11055boundedCAS.cpp -o boundedCAS -pthread

# Compile the Sequential method
g++ Assgn2Src-cs23btech11055sequential.cpp -o sequential -pthread

### Execution

# Run the TAS 
./TAS

# Run the CAS
./CAS

# Run the boundedCAS
./boundedCAS

# Run the Sequential method
./sequential

### The output messages will be written to output.txt, which includes:
CS entry event

Incrementing the counter C to grab a rows/cols/chunks

CS exit event

Checking the validity of a rows/cols/chunks

Final outcome – validity of the Sudoku

Time taken to check the validity of the Sudoku. In case of early exit, the time taken will be less. 

Average time taken by a thread to enter the CS

Average time taken taken by a thread to exit the CS

Worst-case time taken by a thread to enter the CS

Worst-case time taken taken by a thread to exit the CS

### Example Output File Format(`output.txt`)

Thread 1 requests to enter CS1 at 10:00 hrs
Thread 2 requests to enter CS1 at 10:00 hrs
Thread 3 requests to enter CS1 at 10:00 hrs
Thread 1 enters CS1 at 10:02 hrs
Thread 1 grabs row 1 at 10:03 hrs
Thread 1 leaves CS1 at 10:04 hrs
Thread 2 enters CS1 at 10:05 hrs
Thread 2 grabs row 2  at 10:06 hrs.
Thread 1 completes checking of row 1 at 10:07 hrs and finds it as valid. 
Thread 2 leaves CS1 at 10:07 hrs
Thread 3 enters CS1 at 10:08 hrs
Thread 3 grabs row 3  at 10:09 hrs.
Thread 3 leaves CS1 at 10:10 hrs
Thread 2 completes checking of row 2 at 10:10 hrs and finds it as valid. 
.
.
.

Sudoku is valid. 

The total time taken is 25.05 microseconds. 

Average time taken by a thread to enter the CS is 10 microseconds Average time taken by a thread to exit the CS is 2 microseconds
Worst-case time taken by a thread to enter the CS is 20 microseconds
Worst-case time taken by a thread to exit the CS is 5 microseconds