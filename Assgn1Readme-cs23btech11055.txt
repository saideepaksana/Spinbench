# Usage details of Sudoku Validator

This assignment aims to design a multithreaded program which will determine whether a
solution to a Sudoku puzzle is valid or not. The program checks whether the sudoku solution is correct or not by verifying the conditions on the numbers in each row, column, and subgrids. It implements three methods: **Sequential**, **Chunk**, and **Mixed**, to compare their performance or efficiency.

---

## Structure

The directory should contain the following files:

1. **Assgn1Src-cs23btech11055chunck.cpp**: Implements **Chunk** method for Sudoku validation.
2. **Assgn1Src-cs23btech11055mixed.cpp**: Implements **Mixed** method for Sudoku validation.
3. **Assgn1Src-cs23btech11055sequential.cpp**: Implements **Sequential** method for Sudoku validation.
4. **inp.txt**: Contains input Sudoku matrix and the number of threads (`K`) and Sudoku size (`N`).

---

## Input File Format

The input file (`inp.txt`) must follow this format for proper execution of the program.

- The first line of the inp.txt file should contian 2 integers `K` (number of threads) and `N` (size of the Sudoku matrix, `N x N`).
- And the next `N` lines should contain the whole sudoku matrix, with space-separated values.


### Example Input (`inp.txt`):

8 16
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

---

## Compilation and Execution

### Requirements
- **Compiler**: `g++`
- **OS**: Any OS that supports `pthreads`.

### Compilation
To compile the programs, use the following commands in the terminal.

# Compile the Chunk method
g++ Assgn1Src-cs23btech11055chunck.cpp -o chunck -pthread

# Compile the Mixed method
g++ Assgn1Src-cs23btech11055mixed.cpp -o mixed -pthread

# Compile the Sequential method
g++ Assgn1Src-cs23btech11055sequential.cpp -o sequential

### Execution

# Run the Chunk method
./chunck

# Run the Mixed method
./mixed

# Run the Sequential method
./sequential

---

### The output messages will be written to output.txt, which includes:

Validation results for each thread (row, column, or subgrid).
Whether the Sudoku is valid or invalid.
Total time taken for execution.

### Example Output File Format(`output.txt`)

Thread 1 checks row 1 and is valid.
Thread 2 checks column 2 and is valid.
Thread 3 checks grid 1 and is valid.
...
Thread i checks grid m and is valid.
...
Thread j checks row n and is invalid.

Sudoku is invalid.
The total time taken is 25.05 microseconds.