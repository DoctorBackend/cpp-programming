
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>
#include <string>
#include <cctype>
#include <unistd.h>
#include <set>
#include <cstdint>

using namespace std;

#include "sokoban.h"


char **allocate_2D_array(int rows, int columns)
{
    char **array = new char *[rows];
    assert(array);

    for (int r = 0; r < rows; r++)
    {
        array[r] = new char[columns];
        assert(array[r]);
    }

    return array;
}


void deallocate_2D_array(char **array, int rows)
{
    for (int r = 0; r < rows; r++)
    {
        delete [] array[r];
    }

    delete [] array;
}


bool get_level_dimensions(const char *filename, int &height, int &width)
{
    char line[512];

    ifstream input(filename);

    height = width = 0;

    input.getline(line, 512);

    while (input)
    {
        if ((int) strlen(line) > width)
        {
            width = strlen(line);
        }

        height++;
        input.getline(line, 512);
    }

    if (height > 0)
    {
        return true;
    }

    return false;
}


void filter(char *line)
{
    while (*line)
    {
        if (!isprint(*line))
        {
            *line = '\0';
        }

        line++;
    }
}


char **load_level(const char *filename, int &height, int &width)
{
    cout << "Loading level from '" << filename << "'...";

    bool success = get_level_dimensions(filename, height, width);

    if (!success)
    {
        return NULL;
    }

    char **level = allocate_2D_array(height, width + 1);

    ifstream input(filename);

    char line[512];

    for (int r = 0; r < height; r++)
    {
        input.getline(line, 512);
        filter(line);

        while ((int) strlen(line) < width)
        {
            char sp[2] = " ";
            strcat(line, sp);
        }

        strcpy(level[r], line);
    }

    cout << " done (height = " << height << ", width = " << width << ")." << endl;

    return level;
}


void print_level(char **level, int height, int width)
{
    if (width > 10)
    {
        cout << setw(4) << " " << " ";

        for (int c = 0; c < width; c++)
        {
            if (c && (c % 10) == 0)
            {
                cout << c / 10;
            }
            else
            {
                cout << " ";
            }
        }

        cout << endl;
    }

    cout << setw(4) << " " << " ";

    for (int c = 0; c < width; c++)
    {
        cout << (c % 10);
    }

    cout << endl;

    for (int r = 0; r < height; r++)
    {
        cout << setw(4) << r << " ";

        for (int c = 0; c < width; c++)
        {
            cout << level[r][c];
        }

        cout << endl;
    }
}


std::uint64_t level_hash(char **level, int height, int width)
{
    std::uint64_t hash = 0, sum = 0;

    int s1 = 0, s2 = 16;

    for (int r = 0; r < height; r++)
    {
        for (int c = 0; c < width; c++)
        {
            sum += level[r][c];
            hash ^= (level[r][c] << s1);
            hash ^= (sum << s2);

            s1 += 3;
            s2 += 5;

            s1 %= 57;
            s2 %= 57;
        }
    }

    return hash;
}


#ifdef ANIMATE_SOLUTION
void animate_solution(char **level, int height, int width, const char *solution)
{
    print_level(level, height, width);

    bool is_push = false;

    for (unsigned int n = 0; n < strlen(solution); n++)
    {
        cout << "trying " << solution[n] << endl;

        assert(make_move(level, height, width, solution[n], is_push));

        for (int rows = height; rows < SCREEN_HEIGHT; rows++)
        {
            cout << endl;
        }

        print_level(level, height, width);

        usleep(100000);
    }
}
#endif


int goal_squares_without_boxes(char **level, int height, int width)
{
    int count = 0;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (level[i][j] == '.' || level[i][j] == '+')
            {
                count++;
            }
        }
    }

    return count;
}


bool find_player(char **level, int height, int width, int &row, int &column)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (level[i][j] == '@' || level[i][j] == '+')
            {
                row = i;
                column = j;
                return true;
            }
        }
    }

    row = -1;
    column = -1;

    return false;
}


bool make_move(char **level, int height, int width, char dir, bool &is_push)
{
  dir = tolower(dir);
  int row, column;

  if (!find_player(level, height, width, row, column))
  {
    return false;
  }

  int original_row = row;
  int original_column = column;

  switch (dir)
  {
    case 'u':
      row--;
      break;

    case 'd':
      row++;
      break;

    case 'l':
      column--;
      break;

    case 'r':
      column++;
      break;

    default:
            return false;
  }

    // Check whether the player's destination is inside the board
    if (row < 0 || row >= height || column < 0 || column >= width)
    {
        return false;
    }

    // Check whether the player is pushing a box
    if (level[row][column] == '$' || level[row][column] == '*')
    {
        int boxrow = row;
        int boxcolumn = column;

        switch (dir)
        {
            case 'u':
                boxrow--;
                break;

            case 'd':
                boxrow++;
                break;

            case 'l':
                boxcolumn--;
                break;

            case 'r':
                boxcolumn++;
                break;
        }

        // Check whether the box destination is inside the board
        if (boxrow < 0 || boxrow >= height ||
            boxcolumn < 0 || boxcolumn >= width)
        {
            return false;
        }

        // Check whether the box can move
        if (level[boxrow][boxcolumn] == '#' ||
            level[boxrow][boxcolumn] == '$' ||
            level[boxrow][boxcolumn] == '*')
        {
            return false;
        }

        // Move the box
        level[boxrow][boxcolumn] =
            (level[boxrow][boxcolumn] == '.') ? '*' : '$';

        // Move the player onto the box's previous position
        level[row][column] =
            (level[row][column] == '*') ? '+' : '@';

        // Restore the player's previous square
        level[original_row][original_column] =
            (level[original_row][original_column] == '+') ? '.' : ' ';

        is_push = true;
    }
    else
    {
        // Check whether the destination is a wall
        if (level[row][column] == '#')
        {
            return false;
        }

        // Restore the player's previous square
        level[original_row][original_column] =
            (level[original_row][original_column] == '+') ? '.' : ' ';

        // Move the player
        level[row][column] =
            (level[row][column] == '.') ? '+' : '@';
    }

    return true;
}


bool is_deadlock(char** level, int height, int width)
{
    for (int r = 0; r < height; r++)
    {
        for (int c = 0; c < width; c++)
        {
            if (level[r][c] == '$')
            {
                bool up = (r == 0 || level[r - 1][c] == '#');
                bool down = (r == height - 1 || level[r + 1][c] == '#');
                bool left = (c == 0 || level[r][c - 1] == '#');
                bool right = (c == width - 1 || level[r][c + 1] == '#');

                if ((up || down) && (left || right))
                    return true;
            }
        }
    }

    return false;
}



bool solve_level_recursive(char** level, int height, int width,
                           char* solution, int index,
                           set<uint64_t>& visited, char last_move)
{
    // Check whether the puzzle is solved
    if (goal_squares_without_boxes(level, height, width) == 0)
    {
        solution[index] = '\0';
        return true;
    }

    // Check the maximum solution length
    if (index >= MAX_SOLUTION_LENGTH - 1)
        return false;

    // Reject impossible configurations
    if (is_deadlock(level, height, width))
        return false;

    // Calculate the hash of the current board
    uint64_t hash = level_hash(level, height, width);

    // Avoid revisiting configurations
    if (visited.count(hash) > 0)
        return false;

    visited.insert(hash);

    bool is_push;

    char directions[] = {'u', 'd', 'l', 'r'};

    // Find the previous movement direction
    int start = 0;

    for (int i = 0; i < 4; i++)
    {
        if (directions[i] == last_move)
        {
            start = i;
            break;
        }
    }

    // Try the previous direction first
    for (int i = 0; i < 4; i++)
    {
        char dir = directions[(start + i) % 4];

        // Create a backup of the current board
        char** backup = allocate_2D_array(height, width);

        for (int r = 0; r < height; r++)
        {
            for (int c = 0; c < width; c++)
            {
                backup[r][c] = level[r][c];
            }
        }

        if (make_move(level, height, width, dir, is_push))
        {
            // Record the movement
            solution[index] = is_push ?
                              static_cast<char>(toupper(dir)) : dir;

            // Recursively explore the new board
            if (solve_level_recursive(level, height, width,
                                      solution, index + 1,
                                      visited, dir))
            {
                deallocate_2D_array(backup, height);
                return true;
            }

            // This path failed
            solution[index] = '\0';

            // Restore the original board
            for (int r = 0; r < height; r++)
            {
                for (int c = 0; c < width; c++)
                {
                    level[r][c] = backup[r][c];
                }
            }
        }

        deallocate_2D_array(backup, height);
    }

    return false;
}

bool solve_level(char** level, int height, int width, char* solution)
{
    solution[0] = '\0';

    set<uint64_t> visited;

    return solve_level_recursive(level, height, width, solution, 0, visited, '\0');
}