
#include <iostream>
#include <fstream>
#include <cctype>
#include <cstring>
#include <cassert>
#include "minesweeper.h"

using namespace std;

// Loads a 9x9 board from a file.
void load_board(const char *filename, char board[9][9])
{
    cout << "Loading board from file '" << filename << "'... ";

    ifstream in(filename);

    if (!in)
        cout << "Failed!" << endl;

    assert(in);

    char buffer[512];

    int row = 0;
    in.getline(buffer, 512);

    // Read the board one row at a time.
    while (in && row < 9)
    {
        for (int n = 0; n < 9; n++)
        {
            assert(buffer[n] == '.' || buffer[n] == '*' ||
                   buffer[n] == ' ' || buffer[n] == '?' ||
                   isdigit(static_cast<unsigned char>(buffer[n])));

            board[row][n] = buffer[n];
        }

        row++;
        in.getline(buffer, 512);
    }

    cout << ((row == 9) ? "Success!" : "Failed!") << endl;
    assert(row == 9);
}

// Prints one row of the board.
void print_row(const char *data, int row)
{
    cout << (char)('A' + row) << "|";

    for (int i = 0; i < 9; i++)
        cout << ((data[i] == '.') ? ' ' : data[i]);

    cout << "|" << endl;
}

// Displays the complete 9x9 board.
void display_board(const char board[9][9])
{
    cout << "  ";

    for (int r = 0; r < 9; r++)
        cout << (char)('1' + r);

    cout << endl;
    cout << " +---------+" << endl;

    for (int r = 0; r < 9; r++)
        print_row(board[r], r);

    cout << " +---------+" << endl;
}

// Initialises every square as unrevealed.
void initialise_board(char board[9][9])
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            board[r][c] = '?';
        }
    }
}

// Returns true when every non-mine square has been revealed.
bool is_complete(char mines[9][9], char revealed[9][9])
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            // An unrevealed safe square means the game is not complete.
            if (mines[i][j] != '*' && revealed[i][j] == '?')
            {
                return false;
            }
        }
    }

    return true;
}

// Counts the mines in the eight neighbouring squares.
int count_mines(const char* position, char mines[9][9])
{
    int row = *position - 'A';
    int column = *(position + 1) - '1';
    int count = 0;

    // Check all neighbouring positions, including diagonals.
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            // Exclude the square itself.
            if (i != 0 || j != 0)
            {
                // Make sure the neighbouring position is inside the board.
                if (row + i >= 0 && row + i < 9 &&
                    column + j >= 0 && column + j < 9)
                {
                    if (mines[row + i][column + j] == '*')
                    {
                        count++;
                    }
                }
            }
        }
    }

    return count;
}

// Converts row and column indices into a board position such as "A1".
void get_posistion(int row, int column, char* position)
{
    *position = row + 'A';
    *(position + 1) = column + '1';
    *(position + 2) = '\0';
}

// Processes a player's move, either uncovering or flagging a square.
MoveResult make_move(const char* position, char mines[9][9],
                     char revealed[9][9])
{
    // Check that the position contains at least two characters.
    if (position == nullptr || position[0] == '\0' ||
        position[1] == '\0')
    {
        return MoveResult::INVALID_MOVE;
    }

    // Validate the row, column and optional flag character.
    if (*position < 'A' || *position > 'I' ||
        *(position + 1) > '9' || *(position + 1) < '1' ||
        (*(position + 2) != '\0' && *(position + 2) != '*'))
    {
        return MoveResult::INVALID_MOVE;
    }

    int row = *position - 'A';
    int column = *(position + 1) - '1';

    // A square that is already revealed or flagged cannot be selected again.
    if (revealed[row][column] != '?')
    {
        return MoveResult::REDUNDANT_MOVE;
    }

    // Uncovering a mine ends the game.
    if (mines[row][column] == '*' && *(position + 2) == '\0')
    {
        return MoveResult::BLOWN_UP;
    }

    // If there is no third character, uncover the square.
    if (*(position + 2) == '\0')
    {
        char newposition[3];

        get_posistion(row, column, newposition);

        // Count the neighbouring mines and convert the result to a character.
        char count = count_mines(newposition, mines) + '0';

        // Display a blank square when there are no neighbouring mines.
        revealed[row][column] = (count == '0') ? ' ' : count;

        // If the square is blank, recursively uncover its neighbours.
        if (count == '0')
        {
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    if (i != 0 || j != 0)
                    {
                        // Only process neighbouring positions inside the board.
                        if (row + i >= 0 && row + i < 9 &&
                            column + j >= 0 && column + j < 9)
                        {
                            get_posistion(row + i, column + j, newposition);

                            // Recursive call to reveal the neighbouring square.
                            make_move(newposition, mines, revealed);
                        }
                    }
                }
            }
        }
    }
    else
    {
        // A third character '*' means that the player wants to flag the square.
        revealed[row][column] = '*';
    }

    // Check whether all safe squares have been revealed.
    if (is_complete(mines, revealed))
    {
        return MoveResult::SOLVED_BOARD;
    }

    return MoveResult::VALID_MOVE;
}

// Finds one risk-free move using the information on the revealed board.
bool find_safe_move(char revealed[9][9], char move[])
{
    // Start with an empty output string.
    move[0] = '\0';

    for (int row = 0; row < 9; row++)
    {
        for (int column = 0; column < 9; column++)
        {
            // Only numbered and blank revealed squares can provide deductions.
            if (!((revealed[row][column] >= '1' &&
                   revealed[row][column] <= '8') ||
                   revealed[row][column] == ' '))
            {
                continue;
            }

            int flagged = 0;
            int uncovered = 0;
            int numberdisplayedcurrently = 0;

            // Store the coordinates of an unknown neighbouring square.
            int unknownrow = -1;
            int unknowncolumn = -1;

            // Examine all eight neighbouring squares.
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    if (i != 0 || j != 0)
                    {
                        // Check that the neighbour is inside the board.
                        if (row + i >= 0 && row + i < 9 &&
                            column + j >= 0 && column + j < 9)
                        {
                            if (revealed[row + i][column + j] == '*')
                            {
                                flagged++;
                            }
                            else if (revealed[row + i][column + j] == '?')
                            {
                                uncovered++;

                                // Remember the position of an unknown neighbour.
                                unknownrow = row + i;
                                unknowncolumn = column + j;
                            }
                        }
                    }
                }
            }

            // Convert the displayed character into its numerical value.
            numberdisplayedcurrently =
                (revealed[row][column] == ' ') ? 0 :
                revealed[row][column] - '0';

            char movement[4];

            // Rule 1:
            // If all the mines indicated by the number are already flagged,
            // every remaining unknown neighbour is safe to uncover.
            if (uncovered > 0 && flagged == numberdisplayedcurrently)
            {
                get_posistion(unknownrow, unknowncolumn, movement);

                strcpy(move, movement);

                return true;
            }

            // Rule 2:
            // If the flagged and unknown neighbours together equal the number,
            // all remaining unknown neighbours must contain mines.
            else if (uncovered > 0 &&
                     flagged + uncovered == numberdisplayedcurrently)
            {
                get_posistion(unknownrow, unknowncolumn, movement);

                // Add '*' to indicate that this move flags the square.
                movement[2] = '*';
                movement[3] = '\0';

                strcpy(move, movement);

                return true;
            }
        }
    }

    // No risk-free move was found.
    move[0] = '\0';
    return false;
}
