#include <iostream>
#include <cassert>
#include "maze.h"

using namespace std;

int main() 
{
  char **maze;          // 2D array holding the maze characters
  int height, width;    // maze dimensions, set by load_maze

  /* load the maze from "simple.txt" */
  cout << "Loading simple maze...";
  maze = load_maze("simple.txt", height, width);

  assert(maze);         // stop if loading failed
  
  cout << " done (height = " << height << ", width = " << width << ")." << endl << endl;

  /* display the maze with row and column numbers */
  cout << "Printing simple maze:" << endl;
  print_maze(maze,height,width);
  cout << endl;

  /* locate the entrance '>' and the exit 'X' */
  int row = 0, column = 0;    // position of the marker found
  cout << "Finding the entrance:" << endl;
  find_marker('>', maze, height, width, row, column);
  cout << "The entrance is at row " << row << " column " << column << endl << endl;

  cout << "Finding the exit:" << endl;
  find_marker('X', maze, height, width, row, column);
  cout << "The exit is at row " << row << " column " << column << endl << endl;

  /* check whether each move sequence (N, S, E, W) leads from '>' to 'X' */
  cout << "The move sequence 'EEEEESEENN' is ";
  if (!valid_solution("EEEEESEENN", maze, height, width))
    cout << "NOT ";
  cout << "a solution to the maze" << endl << endl;

  cout << "The move sequence 'EEEEEEEESSSSSS' is ";
  if (!valid_solution("EEEEEEEESSSSSS", maze, height, width))
    cout << "NOT ";
  cout << "a solution to the maze" << endl << endl;

  cout << "The move sequence 'ESSSSSSEEEEEEE' is ";
  if (!valid_solution("ESSSSSSEEEEEEE", maze, height, width))
    cout << "NOT ";
  cout << "a solution to the maze" << endl << endl;

  /* find a path from '>' to 'X'; this also marks it in the maze with '#' */
  cout << "A path through the maze from '>' to 'X' is: " << endl;
  cout << find_path(maze, height, width, '>', 'X') << endl << endl;

  cout << "The path is shown below: " << endl;
  print_maze(maze, height, width);
  cout << endl;

  deallocate_2D_array(maze, height);

  /* reload to get a clean maze without the '#' marks */
  maze = load_maze("simple.txt", height, width);
  assert(maze);

  /* search for 'U', which cannot be reached: expect "no solution" */
  cout << "A path through the maze from '>' to 'U' is: " << endl;
  cout << find_path(maze, height, width, '>', 'U') << endl << endl;

  deallocate_2D_array(maze, height);

  return 0;
}