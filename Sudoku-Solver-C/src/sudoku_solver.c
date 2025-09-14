#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <omp.h>

void print_sudoku(int sudoku[12][12])
{
  printf("The Sudoku contains:\n");
  for (int j=0; j<12; j++)
  {
    for (int i=0; i<12;i++)
    {
      printf("%d  ",sudoku[j][i]);
    }
    printf("\n");
  }
}

int check_square (int sudoku[12][12], int num, int row, int col) {
  int row_start = row - row % 3;
  int col_start = col - col % 3 ;
  for (int i = row_start; i < row_start + 3; i++) {
    for (int j = col_start; j < col_start + 3; j++) {
      if (sudoku[i][j] == num) {
        return 0;
      }
    }
  }
  return 1;
}

int check_sudoku(int sudoku[12][12], int num, int row, int col)
{
  for (int i = 0; i < 12; i++) {
    if (num == sudoku[i][col]) {
      return 0;
    }
  }
  for (int j = 0; j < 12; j++) {
    if (num == sudoku[row][j]) {
      return 0;
    }
  }
  if (check_square(sudoku, num, row, col) == 0) {
    return 0;
  }
  return 1;  
}

int solved(int sudoku[12][12], int *rows, int *columns) 
{
  for (int i = 0; i < 12; i++) {
    for (int j = 0; j < 12; j++) {
      if (sudoku[i][j] == 0) {
        *(rows) = i;
        *(columns) = j;
        return 0;
      }
    }
  }
  return 1;  
}

int sudoku_solver_pro (int sudoku[12][12], int depth) {
  int rows;
  int columns;
  if (solved(sudoku, &rows, &columns) == 1) {
    return 1;
  }
  for (int i = 1; i <= 12; i++) {
    if (check_sudoku(sudoku, i, rows, columns) == 1) {
      sudoku[rows][columns] = i;
      if (sudoku_solver_pro(sudoku, depth)) {
        return 1;
      }
      sudoku[rows][columns] = 0;
    }
  }
  return 0;
}

void solve_sudoku(int sudoku[12][12], int depth)
{ 
  sudoku_solver_pro(sudoku, depth);
}

#ifndef __testing

int main()
{
  double starttime, stoptime;

   int Sudoku[12][12] = {
    {1, 0, 3, 0,   5, 0, 7, 0,   9, 0, 11, 0},
    {0, 6, 0, 8,   0,10, 0,12,   0, 2, 0, 4},
    {3, 0, 1, 0,   7, 0, 5, 0,  11, 0, 9, 0},
    {0, 8, 0, 6,   0,12, 0,10,   0, 4, 0, 2},

    {5, 0, 7, 0,   1, 0, 3, 0,   9, 0, 11, 0},
    {0,10, 0,12,   0, 2, 0, 4,   0, 6, 0, 8},
    {9, 0,11, 0,   3, 0, 1, 0,   7, 0, 5, 0},
    {0,12, 0,10,   0, 4, 0, 2,   0, 8, 0, 6},

    {2, 0, 4, 0,   6, 0, 8, 0,  10, 0,12, 0},
    {0, 1, 0, 3,   0, 5, 0, 7,   0, 9, 0,11},
    {6, 0, 8, 0,  10, 0,12, 0,   2, 0, 4, 0},
    {0, 3, 0, 1,   0, 7, 0, 5,   0,11, 0, 9},
};


  printf("Input puzzle is:\n");
  print_sudoku(Sudoku);
  
  starttime = omp_get_wtime();
  solve_sudoku(Sudoku,0);
  
  printf("Solution is:\n");
  print_sudoku(Sudoku);
  stoptime = omp_get_wtime();
	printf("Tempo de execucao: %3.2f segundos\n", stoptime-starttime);
  
}

#endif