
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>
#include <cctype>

using namespace std;

// Allocates memory for a 2D array.
char **allocate_2D_array(int rows, int columns) {
  char **m = new char *[rows];
  assert(m);
  for (int r=0; r<rows; r++) {
    m[r] = new char[columns];
    assert(m[r]);
  }
  return m;
}

// Frees the memory used by a 2D array.
void deallocate_2D_array(char **m, int rows) {
  for (int r=0; r<rows; r++)
    delete [] m[r];
  delete [] m;
}

// Reads the file and finds the height and width of the board.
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

// Loads the board from a file into a 2D array.
char **load_board(const char *filename, int &height, int &width) {

  cout << "Loading puzzle board from '" << filename << "'...";
  
  bool success = get_board_dimensions(filename, height, width);
  
  if (!success)
    return NULL;

  char **m = allocate_2D_array(height, width + 1);
  
  ifstream input(filename);

  char line[512];

  for (int r = 0; r<height; r++) {
    input.getline(line, 512);
    strcpy(m[r], line);
  }

  cout << " done (height = " << height << ", width = " << width << ")." << endl;
    
  return m;
}

// Prints the board with column letters and row numbers.
void print_board(char **board, int height, int width) {
  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    cout << static_cast<char>('A' + c);
  cout << endl;

  for (int r=0; r<height; r++) {
    cout << setw(4) << r << " ";    
    for (int c=0; c<width; c++) 
      cout << board[r][c];
    cout << endl;
  }
}

// Checks whether two boards are identical.
bool are_identical(char** first, char** second, int height, int width)
{
    // Compare every cell in both boards.
    for(int i=0; i<height; i++)
    {
        for(int j=0; j<width; j++)
        {
            if(first[i][j] != second[i][j])
            {
                return false;
            }
        }
    }
    return true;
}


// Attempts to perform the requested move.
bool make_move(char** board, const char* move, int height, int length)
{
    if(strlen(move) != 3)
    {
        return false;
    }
    // Check whether the column, row and direction are valid.
    if(*move < 'A' || *move > 'G' ||
       *(move+1) > '6' || *(move+1) < '0' ||
       (*(move+2) != 'S' && *(move+2) != 'N' &&
        *(move+2) != 'E' && *(move+2) != 'W'))
    {
        return false;
    }
    
    // Convert the row and column characters into integers.
    int initialrow = *(move+1) - '0';
    int initialcolumn = *move - 'A';
    
    // The starting position must contain a marble.
    if(board[initialrow][initialcolumn] != 'O')
    {
        return false;
    }
    
    // Store the coordinates of the destination and jumped position.
    int finalrow = initialrow;
    int finalcolumn = initialcolumn;
    int hoppedrow = initialrow;
    int hoppedcolumn = initialcolumn;

    char direction = *(move+2);

    // Calculate the new coordinates according to the direction.
    switch (direction)
    {
        case 'N':
            hoppedrow-=1;
            finalrow-=2;
            break;

        case 'S':
            hoppedrow+=1;
            finalrow+=2;
            break;

        case 'E':
            hoppedcolumn+=1;
            finalcolumn+=2;
            break;

        case 'W':
            hoppedcolumn-=1;
            finalcolumn-=2;
            break;
    }
    
    // Check that both positions are inside the board.
    if(finalrow < 0 || finalrow >= height ||
       finalcolumn < 0 || finalcolumn >= length ||
       hoppedrow < 0 || hoppedrow >= height ||
       hoppedcolumn < 0 || hoppedcolumn >= length)
    {
        return false;
    }
    
    // The jumped position must contain a marble and the destination must be empty.
    if(board[hoppedrow][hoppedcolumn] != 'O' ||
       board[finalrow][finalcolumn] != '_')
    {
        return false;
    }

    // Remove the starting marble and the jumped marble.
    board[initialrow][initialcolumn] = '_';
    board[hoppedrow][hoppedcolumn] = '_';

    // Place the moving marble in the destination.
    board[finalrow][finalcolumn] = 'O';

    return true;
}

bool search_solution(char** begin, char** end, int height, int width, char* solution, int depth)
{
    // The four possible directions.
    char directions[] = {'N', 'S', 'E', 'W'};

    // Check whether the current board matches the target.
    if(are_identical(begin, end, height, width))
    {
        // Remove the final comma if the solution contains any moves.
        int len = strlen(solution);
        if(len > 0)
        {
            solution[len-1] = '\0';
        }
        return true;
    }

    // Stop if no more moves are allowed.
    if(depth <= 0)
    {
        return false;
    }

    // Try every row and column as a possible starting position.
    for(int row = 0; row < height; row++)
    {
        for(int column = 0; column < width; column++)
        {
            // Create a move using the column, row and direction.
            char move[4];

            move[0] = column + 'A';
            move[1] = row + '0';
            move[3] = '\0';

            // Try all four possible directions.
            for(int i = 0; i < 4; i++)
            {
                move[2] = directions[i];

                // Store the original coordinates.
                int initialrow = row;
                int initialcolumn = column;

                int hoppedrow = row;
                int hoppedcolumn = column;

                int finalrow = row;
                int finalcolumn = column;

                // Calculate the jumped and destination positions.
                switch (move[2])
                {
                    case 'N':
                        hoppedrow--;
                        finalrow -= 2;
                        break;

                    case 'S':
                        hoppedrow++;
                        finalrow += 2;
                        break;

                    case 'E':
                        hoppedcolumn++;
                        finalcolumn += 2;
                        break;

                    case 'W':
                        hoppedcolumn--;
                        finalcolumn -= 2;
                        break;
                }

                // Continue only if the move is valid.
                if(make_move(begin, move, height, width))
                {
                    // Remember the current length of the solution.
                    int old_length = strlen(solution);

                    // Add the move to the solution string.
                    strcat(solution, move);
                    strcat(solution, ",");

                    // Search for the remaining moves recursively.
                    if(search_solution(begin, end, height, width,
                                     solution, depth-1))
                    {
                        return true;
                    }

                    // Undo the move to restore the previous board.
                    begin[initialrow][initialcolumn] = 'O';
                    begin[hoppedrow][hoppedcolumn] = 'O';
                    begin[finalrow][finalcolumn] = '_';

                    // Remove the unsuccessful move from the solution.
                    solution[old_length] = '\0';
                }
            }
        }
    }

    // No valid sequence of moves was found.
    return false;
}

// Searches recursively for a sequence of moves that reaches the target board.
bool find_solution(char** begin, char** end, int height, int width, char* solution)
{
    solution[0]='\0';
    return search_solution(begin, end, height, width, solution, 6);
}
