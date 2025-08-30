#include <iostream> 
#include <vector>
#include <fstream>                                                                           // For file handling, input file and output file.
#include <sstream> 

#include <cmath>                                                                             // For some predefined mathematical operations.

#include <chrono>                                                                            // Measures execution time of the program.

using namespace std;

vector<vector<int>> sudoku;                                                                  // Vector that stores the sudoku.
int K, N, taskInc;                                                                                    // Global Varibles for number of threads & sudoku size.
int r1 = 0, c1 = 0, g1 = 0;                                                                  // Global variles to say confirm whether each row, column, grid is valud or not.                   

ofstream outputfile("output.txt");                                                           // Output file stream for writing the output.



void rowchecking()                                                                          //  Function that checks the validity of the row.
{   
    for (int i = 0; i < N; i++)
    {
        vector<bool> seen(N + 1, 0);
        for (int j = 0; j < N; j++) 
        {
            int num = sudoku[i][j];
            if (num < 1 || num > N || seen[num]) 
            {
                outputfile << "Row " << i + 1 << " is invalid.\n";
                return;
            }
            seen[num] = 1;
        }
        outputfile << "Row " << i + 1 << " is valid.\n";
        r1 = 1;
    }
}

void columnchecking()                                                                       // Function that checks validity of the column.
{
    for (int j = 0; j < N; j++)
    {
        vector<bool> seen(N + 1, 0);
        for (int i = 0; i < N; i++) 
        {
            int num = sudoku[i][j];
            if (num < 1 || num > N || seen[num]) 
            {
                outputfile << "Column " << j + 1 << " is invalid.\n";
                return;
            }
            seen[num] = 1;
        }
        outputfile << "Column " << j + 1 << " is valid.\n";
    }
    c1 = 1;
}

void gridchecking()                                                                 // Function to check the validity of the grid.
{
    int n = sqrt(N);

    for (int l = 0; l < N; l++) 
    {
        vector<bool> seen(N + 1, 0);
        int srow = (l / n) * n;
        int start_col = (l % n) * n;
        for (int i = srow; i < srow + n; i++) 
        {
            for (int j = start_col; j < start_col + n; j++) 
            {
                int num = sudoku[i][j];
                if (num < 1 || num > N || seen[num]) 
                {
                    outputfile << "Grid " << l + 1 << " is invalid.\n";
                    return;
                }
                seen[num] = 1;
            }
        }
        outputfile << "Grid " << l + 1 << " is valid.\n";
    }
    g1 = 1;
}



int main()
{
    ifstream inputfile("inp.txt");                                                           // Input file stream for reading the input from the input.txt file.
    inputfile >> K >> N >> taskInc;                                                                     // Assigning values from input file to number of threads and the size of the sudoku from the input file.

    sudoku.resize(N, vector<int>(N));                                                        // Resizing.

    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) inputfile >> sudoku[i][j];       // Noting all the N^2 numbers into vector sudoku.
                                                                                              

    vector<int> tracking(K, 1);                                                              // Resizing tracking vector.   

    auto timestarts = chrono::high_resolution_clock::now();                                 // Start time of the program.

    rowchecking();
    columnchecking();
    gridchecking();

    outputfile << " " << endl;

    bool valid = 1;                                                                           // Flag to check if the sudoku is valid or not.
    if (r1 == 0 || c1 == 0 || g1 == 0) valid = 0;


    if (valid) outputfile << "Sudoku is valid\n";                                             // If the sudoku is valid.
    else outputfile << "Sudoku is invalid\n";                                                 // If the sudoku is invalid.

    auto timeends = chrono::high_resolution_clock::now();

    chrono::duration<double> timedur = timeends - timestarts;

    outputfile << "Execution time: " << timedur.count() * 1e6 << " microseconds.\n";            // Total time taken by the program.

    return 0;

}