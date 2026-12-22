#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>
#include "maze.h"

using namespace std;

/* allocate a rows x columns 2D array of characters on the heap */
char **allocate_2D_array(int rows, int columns) 
{

  char **m = new char *[rows];      // array of row pointers
  assert(m);
  for (int r=0; r<rows; r++) 
  {
    m[r] = new char[columns];       // one array per row
    assert(m[r]);
  }
  return m;
}

/* free each row, then the array of row pointers */
void deallocate_2D_array(char **m, int rows) {
  for (int r=0; r<rows; r++)
    delete [] m[r];
  delete [] m;
}

/* find the maze size: height = number of lines, width = longest line.
   Returns false if nothing could be read */
bool get_maze_dimensions(const char *filename, int &height, int &width)
{
  char line[512];
  
  ifstream input(filename);

  height = width = 0;

  input.getline(line,512);  
  while (input) {
    if ( (int) strlen(line) > width)
      width = strlen(line);
    height++;
    input.getline(line,512);  
  }

  if (height > 0)
    return true;
  return false;
}

/* load a maze from a file; returns NULL on failure */
char **load_maze(const char *filename, int &height, int &width) {

  bool success = get_maze_dimensions(filename, height, width);
  
  if (!success)
    return NULL;

  char **m = allocate_2D_array(height, width);
  
  ifstream input(filename);   // reopen to read from the start

  char line[512];

  for (int r = 0; r<height; r++) {
    input.getline(line, 512);
    strcpy(m[r], line);
  }
  
  return m;
}

/* print the maze with row and column numbers */
void print_maze(char **m, int height, int width) 
{
  /* tens digit of the column numbers */
  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    if (c && (c % 10) == 0) 
      cout << c/10;
    else
      cout << " ";
  cout << endl;

  /* units digit of the column numbers */
  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    cout << (c % 10);
  cout << endl;

  /* each row, preceded by its row number */
  for (int r=0; r<height; r++) 
  {
    cout << setw(4) << r << " ";    
    for (int c=0; c<width; c++) 
      cout << m[r][c];
    cout << endl;
  }
}

/* find the first occurrence of ch; sets row and column to -1 if absent */
bool find_marker(char ch ,  char** maze , int height , int width , int& row , int& column)
{
    for(int i=0;i<height;i++)
    {
        for(int j=0;j<width;j++)
        {
            if(maze[i][j]==ch)
            {
                row = i;
                column = j;
                return true ;
            }
        }
    }
    row=-1;
    column=-1;
    return false;
}

/* check that the moves in path lead from '>' to 'X' without
   leaving the maze or hitting a wall */
bool valid_solution(const char* path , char** maze , int height , int width)
{
    int row, column ;                  // current position
    int targetrow , targetcolumn;      // exit position
    if(!find_marker('>',maze , height , width , row , column) || !find_marker('X',maze , height , width , targetrow , targetcolumn))
    {
        return false;
    }
    
    while(*path!='\0')                 // one move per character
    {
        switch(*path)
        {
            case 'N' : row-- ; break;
            case 'S' : row++ ; break;
            case 'E' : column++ ; break;
            case 'W' : column-- ; break;
        }
        /* out of bounds */
        if(row >= height || row < 0  || column >= width  || column < 0)
        {
            return false;
        }   
        /* hit a wall */
        if(maze[row][column]=='|' || maze[row][column]=='-' || maze[row][column]=='+')
        {
            return false;
        }
        path++;
    }
    /* valid only if we finish on the exit */
    if(row==targetrow && column==targetcolumn)
    {
        return true;
    }
    return false;
}

/* depth-first search with backtracking. Writes the moves into path
   and marks the successful route with '#' */
bool find_path_recursively(char** maze , int height , int width , int start_row , int start_column , int end_row , int end_column , char* path)
{

    char directions[]={'N','S','E','W'};

    /* base case: reached the target */
    if(start_row==end_row && start_column==end_column)
    {
        maze[start_row][start_column]='#';
        *path='\0';                    // terminate the string
        return true;
    }

    for(int i = 0; i < 4; i++)
    {
        int  new_row = start_row ;
        int new_column = start_column ;
        switch (directions[i])
        {
            case 'N' : new_row-- ; break;
            case 'S' : new_row++ ; break;
            case 'E' : new_column++ ; break;
            case 'W' : new_column-- ; break;
        }
        /* only move inside the maze, onto a space or the target */
        if(new_row>=0 && new_row<height && new_column>=0 && new_column<width && (maze[new_row][new_column]==' ' || (new_row == end_row && new_column == end_column)))
        {
            char previous = maze[start_row][start_column];
            *path = directions[i];             // record the move
            maze[start_row][start_column]='#'; // mark as visited
            if(find_path_recursively(maze , height ,  width ,  new_row , new_column , end_row , end_column , path+1))
            {
                return true;
            }
            /* dead end: undo the mark and the move */
            maze[start_row][start_column]=previous;
            *path='\0';
        }
    }
    return false;
}

/* return the moves from start to end, or "no solution" */
const char* find_path(char** maze , int height , int width , char start , char end)
{
    int row, column ;
    int targetrow , targetcolumn;
    char* path = new char[height * width + 1];   // longest possible path + '\0'
    path[0] = '\0';
    char* path_for_recursion = path;
    if(!find_marker(start,maze , height , width , row , column) || !find_marker(end,maze , height , width , targetrow , targetcolumn))
    {
        delete[] path;
        return "no solution";
    }

    if(find_path_recursively(maze , height , width , row , column , targetrow , targetcolumn ,  path_for_recursion))
    {
        return path;
    }
    delete[] path;
    return "no solution";
}