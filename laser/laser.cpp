#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>
#include <cctype>
#include "laser.h"

using namespace std;


// Allocate a dynamic 2D array for the board
char **allocate_2D_array(int rows, int columns) {
  char **array = new char *[rows];
  assert(array);
  for (int r=0; r<rows; r++) {
    array[r] = new char[columns];
    assert(array[r]);
  }
  return array;
}


// Deallocate the memory used by the 2D array
void deallocate_2D_array(char **array, int rows) {
  for (int r=0; r<rows; r++)
    delete [] array[r];
  delete [] array;
}


// Find the height and width of the board stored in the file
bool get_board_dimensions(const char *filename, int &height, int &width) {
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


// Remove non-printable characters from a line
void filter (char *line) {
  while (*line) {
    if (!isprint(*line))
     *line = '\0';
    line++;
  }
}


// Load the board from a text file into a dynamic 2D array
char **load_board(const char *filename, int &height, int &width) {

  bool success = get_board_dimensions(filename, height, width);

  if (!success)
    return NULL;

  char **board = allocate_2D_array(height, width + 1);

  ifstream input(filename);

  char line[512];

  for (int r = 0; r<height; r++) {
    input.getline(line, 512);
    filter(line);
    strcpy(board[r], line);
  }

  return board;
}


// Print the board with row and column numbers
void print_board(char **board, int height, int width) {
  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    if (c && (c % 10) == 0)
      cout << c/10;
    else
      cout << " ";
  cout << endl;

  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    cout << (c % 10);
  cout << endl;

  for (int r=0; r<height; r++) {
    cout << setw(4) << r << " ";
    for (int c=0; c<width; c++)
      cout << board[r][c];
    cout << endl;
  }
}


// Find the laser in the leftmost column
bool find_laser(char** board , int height , int width , int& row)
{
    for(int i=0;i<height;i++)
    {
        if(board[i][0]=='>')
        {
            row = i;
            return true;
        }
    }

    // -1 means that no laser was found
    row=-1;
    return false;
}


// Find the alphabetical label attached diagonally to a mirror
char mirror_label(char** board, int height, int width, int row, int column)
{
    // Check that the mirror coordinates are inside the board
    if (row >= height || row < 0 || column >= width || column < 0)
    {
        return '\0';
    }

    // Return if this position does not contain a mirror
    if (board[row][column] != '\\' && board[row][column] != '/')
    {
        return '\0';
    }

    // Check the two diagonal positions depending on the mirror orientation
    int dr[] = {-1, 1};
    int dc[2];

    if (board[row][column] == '/')
    {
        // '/' checks upper-right and lower-left
        dc[0] = 1;
        dc[1] = -1;
    }
    else // mirror is '\'
    {
        // '\' checks upper-left and lower-right
        dc[0] = -1;
        dc[1] = 1;
    }

    // Look for an alphabetical label in the two diagonal positions
    for (int i = 0; i < 2; i++)
    {
        int new_row = row + dr[i];
        int new_col = column + dc[i];

        // Make sure the neighbouring position is inside the board
        if (new_row >= 0 && new_row < height &&
            new_col >= 0 && new_col < width)
        {
            if (isalpha(static_cast<unsigned char>(board[new_row][new_col])))
            {
                return board[new_row][new_col];
            }
        }
    }

    // No alphabetical label was found
    return '\0';
}


// Change the laser direction according to the mirror orientation
void reflect(Direction& direction, char mirror)
{
    if (mirror == '/')
    {
        switch (direction)
        {
            case EAST:  direction = NORTH; break;
            case WEST:  direction = SOUTH; break;
            case SOUTH: direction = WEST;  break;
            case NORTH: direction = EAST;  break;
        }
    }
    else if (mirror == '\\')
    {
        switch (direction)
        {
            case EAST:  direction = SOUTH; break;
            case WEST:  direction = NORTH; break;
            case SOUTH: direction = EAST;  break;
            case NORTH: direction = WEST;  break;
        }
    }
}


// Draw the laser path using '-', '|', or '+' for intersections
void draw_path(char** board , int row , int column , Direction direction)
{
    char path;

    // Horizontal or vertical path depending on the laser direction
    if(direction==EAST || direction==WEST)
    {
        path='-';
    }
    else
    {
        path='|';
    }

    // Draw the path only on empty spaces
    if (board[row][column] == ' ')
    {
        board[row][column] = path;
    }
    // If horizontal and vertical paths cross, draw '+'
    else if((board[row][column]=='-' && path=='|' ) ||
            (board[row][column]=='|' && path=='-' ))
    {
        board[row][column] = '+';
    }
}


// Trace the laser, collect mirror labels and record where it stops
bool shoot(char** board , int height , int width , char* message ,
           int& last_row , int& last_column )
{
    int row ;
    message[0]='\0';

    // Find the starting position of the laser
    if(!find_laser(board, height, width, row))
    {
        last_row = -1;
        last_column = -1;
        return false;
    }

    // The laser starts moving to the right
    int column = 1;
    Direction direction = EAST;
    int message_index = 0;

    while(true)
    {
        char cell=board[row][column];

        // Stop when the laser reaches a wall, unknown cell or absorber
        if (cell == '#' || cell == '?' || cell == '@')
        {
            last_row = row;
            last_column = column;

            // Terminate the collected message
            message[message_index] = '\0';

            // Success only if the laser reaches the absorber
            return cell == '@';
        }

        // Draw the current section of the laser path
        draw_path(board, row, column, direction);

        // If the laser reaches a mirror, collect its label and reflect
        if(cell=='\\' || cell=='/')
        {
            char label = mirror_label(board, height, width, row, column);

            if (label != '\0')
            {
                message[message_index] = label;
                message_index++;
            }

            // Change the laser direction according to the mirror
            reflect(direction , cell);
        }

        // Move one cell in the current direction
        switch (direction)
        {
            case EAST:
                column++;
                break;
            case WEST:
                column--;
                break;
            case NORTH:
                row--;
                break;
            case SOUTH:
                row++;
                break;
        }
    }
}


// Remove all laser path symbols from the board
void clear_path(char** board, int height, int width)
{
    for (int r = 0; r < height; r++)
    {
        for (int c = 0; c < width; c++)
        {
            if (board[r][c] == '-' ||
                board[r][c] == '|' ||
                board[r][c] == '+')
            {
                board[r][c] = ' ';
            }
        }
    }
}


// Recursively replace question marks until the laser reaches the absorber
// with the correct target message
bool solve(char** board , int height , int width , const char* target)
{
    // Store the coordinates of the question mark where the laser stops
    // -1 means that no valid position has been found yet
    int question_row = -1;
    int question_column = -1;

    // Store the message collected by the laser
    char message[height * width + 1];

    // Store the final position of the laser after shooting
    int last_row;
    int last_column;

    // Shoot the laser to see how far it can travel with the current board
    bool success = shoot(
        board, height, width,
        message, last_row, last_column);

    // BASE CASE: the laser has reached the absorber
    if (success)
    {
        // Check whether the collected message matches the target
        if (strcmp(message, target) == 0)
        {
            // Replace any question marks not encountered by the laser with spaces
            for (int r = 0; r < height; r++)
            {
                for (int c = 0; c < width; c++)
                {
                    if (board[r][c] == '?')
                        board[r][c] = ' ';
                }
            }

            // The correct solution has been found
            return true;
        }

        // The laser reached the absorber, but collected the wrong message
        clear_path(board, height, width);
        return false;
    }

    // Check whether the laser stopped at a question mark
    // If not, there is no useful question mark to replace in this attempt
    if (last_row == -1 || board[last_row][last_column] != '?')
    {
        clear_path(board, height, width);
        return false;
    }

    // Save the coordinates of the question mark where the laser stopped
    question_row = last_row;
    question_column = last_column;

    // Remove the path drawn by the previous shooting attempt
    clear_path(board, height, width);

    // The three possible replacements for a question mark
    char possibilities[] = {' ', '/', '\\'};

    // Try each possible replacement
    for (int i = 0; i < 3; i++)
    {
        // Replace the question mark with the current possibility
        board[question_row][question_column] = possibilities[i];

        // Recursively try to solve the board with this replacement
        if (solve(board, height, width, target))
        {
            // A solution was found, so keep this replacement
            return true;
        }

        // Backtrack: restore the original question mark if this attempt failed
        board[question_row][question_column] = '?';
    }

    // None of the three possibilities produced a solution
    return false;
}