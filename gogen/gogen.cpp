#include <iostream>
#include <fstream>
#include <cassert>
#include <cstring>
#include <cctype>
#include <cstdlib>

#include "common.h"
#include "mask.h"
#include "gogen.h"

using namespace std;

// Allocate a dynamic 2D array
char **allocate_2D_array(int rows, int columns)
{
    char **m = new char *[rows];
    assert(m);

    for (int r = 0; r < rows; r++) 
    {
        m[r] = new char[columns];
        assert(m[r]);
    }

    return m;
}

// Deallocate a dynamic 2D array
void deallocate_2D_array(char **m, int rows) 
{
    for (int r = 0; r < rows; r++)
    {
        delete [] m[r];
    }

    delete [] m;
}

// Remove unprintable characters such as carriage returns and newlines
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

// Load a 5x5 board from a file
char **load_board(const char *filename) 
{
    char **board = allocate_2D_array(5, 6);
    ifstream input(filename);
    assert(input);

    char buffer[512];
    int lines = 0;

    input.getline(buffer, 512);

    while (input && lines < HEIGHT) 
    {
        filter(buffer);

        if (strlen(buffer) != WIDTH)
        {   
            cout << "WARNING bad input = [" << buffer << "]" << endl;
        }

        assert(strlen(buffer) == WIDTH);
        strcpy(board[lines], buffer);

        input.getline(buffer, 512);
        lines++;
    }

    input.close();
    return board;
}

// Save the board to a file
bool save_board(char **board, const char *filename) 
{
    ofstream out(filename);

    if (!out)
    {
        return false;
    }

    for (int r = 0; r < HEIGHT; r++) 
    {
        for (int c = 0; c < WIDTH; c++)
        {
            out << board[r][c];
        }

        out << endl;
    }

    bool result = out.good();
    out.close();

    return result;
}

// Count the number of words in a file
int count_words(const char *filename) 
{
    char word[512];
    int count = 0;

    ifstream in(filename);

    while (in >> word)
        count++;

    in.close();
    return count;
}

// Load words into a NULL-terminated array
char **load_words(const char *filename) 
{
    int count = count_words(filename);
    ifstream in(filename);
    assert(in);

    int n = 0;
    char **buffer = new char *[count + 1];

    char word[512];

    for (; (in >> word) && n < count; n++) 
    {
        buffer[n] = new char[strlen(word) + 1];
        strcpy(buffer[n], word);
    }

    buffer[n] = NULL;

    in.close();
    return buffer;
}

// Print the board
void print_board(char **board) 
{
    for (int r = 0; r < HEIGHT; r++) 
    {
        for (int c = 0; c < WIDTH; c++) 
        {
            cout << "[" << board[r][c] << "]";

            if (c < WIDTH - 1)
            {
                cout << "--";
            }
        }

        cout << endl;

        if (r < HEIGHT - 1) {
            cout << " | \\/ | \\/ | \\/ | \\/ |" << endl;
            cout << " | /\\ | /\\ | /\\ | /\\ |" << endl;
        }
    }
}

// Print all words
void print_words(char **words) 
{
    for (int n = 0; words[n]; n++)
        cout << words[n] << endl;
}

// Free the memory allocated for the board
void delete_board(char **board)
{
    deallocate_2D_array(board, HEIGHT);
}

// Free the memory allocated for the words
void delete_words(char **words) 
{
    int count = 0;

    for (; words[count]; count++);

    deallocate_2D_array(words, count);
}

// Find the position of a character on the board
bool get_position(char** board, char ch, int& row, int& column)
{
    for (int i = 0; i < 5; i++) 
    {
        for (int j = 0; j < 5; j++) 
        {
            if (board[i][j] == ch) 
            {
                row = i;
                column = j;
                return true;
            }
        }
    }

    // Character was not found
    row = -1;
    column = -1;

    return false;
}

// Check whether a character appears exactly once
bool appears_once(char** board, char ch) 
{
    int count = 0;

    for (int i = 0; i < 5; i++) 
    {
        for (int j = 0; j < 5; j++) 
        {
            if (board[i][j] == ch)
                count++;
        }
    }

    return count == 1;
}

// Check whether the completed board satisfies all puzzle rules
bool valid_solution(char** board, char** words) 
{
    // Every letter from A to Y must appear exactly once
    for (char ch = 'A'; ch <= 'Y'; ch++) 
    {
        if (!appears_once(board, ch))
        {
            return false;
        }
    }

    // Consecutive letters in every word must be neighbours
    for (int i = 0; words[i]; i++) 
    {
        for (int j = 0; j < strlen(words[i]) - 1; j++) 
        {
            int row1, col1;
            int row2, col2;

            if (get_position(board, words[i][j], row1, col1) && get_position(board, words[i][j + 1], row2, col2)) 
            {

                if (!(abs(row1 - row2) <= 1 &&
                      abs(col1 - col2) <= 1))
                    return false;
            }
        }
    }

    return true;
}

// Update the possible positions of a character
void update(char** board, char ch, Mask& mask) 
{
    for (int i = 0; i < 5; i++) 
    {
        for (int j = 0; j < 5; j++) 
        {

            // If the character is already placed, fix its position
            if (board[i][j] == ch) 
            {
                mask.set_all(false);
                mask[i][j] = true;
                return;
            }
            // Remove positions occupied by other characters
            else if (isalpha(board[i][j])) 
            {
                mask[i][j] = false;
            }
        }
    }

    // If only one position remains, place the character there
    int count = 0;
    int row = -1, column = -1;

    for (int i = 0; i < 5; i++) 
    {
        for (int j = 0; j < 5; j++) 
        {
            if (mask[i][j] == true) 
            {
                row = i;
                column = j;
                count++;
            }
        }
    }

    if (count == 1)
        board[row][column] = ch;
}

// Restrict two masks to positions where their characters can be neighbours
void neighbourhood_intersect(Mask& e, Mask& r) 
{
    Mask e_neighbour = e.neighbourhood();
    Mask r_neighbour = r.neighbourhood();

    e.intersect_with(r_neighbour);
    r.intersect_with(e_neighbour);
}

// Apply adjacency constraints to every consecutive pair of letters
void refine_masks(char** words, Mask masks[]) 
{
    for (int i = 0; words[i]; i++) 
    {
        for (int j = 0; j < strlen(words[i]) - 1; j++) 
        {
            char first = words[i][j];
            char second = words[i][j + 1];

            neighbourhood_intersect(masks[first - 'A'] , masks[second - 'A']);
        }
    }
}

// Recursively search for a valid board using backtracking
bool solve_board_recursively(char** board, char** words, Mask masks[])
{
    int best = -1;
    int minimum = 26;

    // Select the unresolved letter with the fewest possible positions
    for (int i = 0; i < 25; i++) 
    {
        int possibilities = masks[i].count();

        if (possibilities > 1 && possibilities < minimum) {
            minimum = possibilities;
            best = i;
        }
    }

    // Stop if any letter has no possible position
    for (int i = 0; i < 25; i++) 
    {
        if (masks[i].count() == 0)
            return false;
    }

    // If no unresolved letters remain, validate the board
    if (best == -1)
    {
        return valid_solution(board, words);
    }

    // Try every possible position for the selected letter
    for (int r = 0; r < 5; r++) 
    {
        for (int c = 0; c < 5; c++) 
        {
            if (masks[best][r][c]) 
            {

                // Create an independent copy for this attempt
                char** copied_board = allocate_2D_array(5, 5);

                for (int i = 0; i < 5; i++) 
                {
                    for (int j = 0; j < 5; j++)
                    {
                        copied_board[i][j] = board[i][j];
                    }
                }

                // Copy all masks so failed attempts do not affect the original
                Mask copied_masks[25];

                for (int i = 0; i < 25; i++)
                {
                    copied_masks[i] = masks[i];
                }

                // Place the selected letter at the chosen position
                copied_board[r][c] = 'A' + best;

                copied_masks[best].set_all(false);
                copied_masks[best].set_element(r, c, true);

                // Update all possible positions according to the new board
                for (int i = 0; i < 25; i++)
                    update(copied_board, 'A' + i, copied_masks[i]);

                // Reapply adjacency constraints
                refine_masks(words, copied_masks);

                // Recursively investigate this attempt
                if (solve_board_recursively(copied_board, words, copied_masks)) {

                    // Copy the successful solution to the original board
                    for (int i = 0; i < 5; i++) {
                        for (int j = 0; j < 5; j++)
                            board[i][j] = copied_board[i][j];
                    }

                    deallocate_2D_array(copied_board, 5);
                    return true;
                }

                // Discard the failed attempt and try another position
                deallocate_2D_array(copied_board, 5);
            }
        }
    }

    // No possible position produced a valid solution
    return false;
}

// Initialise masks and start the recursive search
bool solve_board(char** board, char** words) 
{
    Mask masks[25];

    // Initialise possible positions for every letter
    for (int i = 0; i < 25; i++)
    {
        update(board, 'A' + i, masks[i]);
    }

    // Apply the initial adjacency constraints
    refine_masks(words, masks);

    // Start recursive backtracking
    return solve_board_recursively(board, words, masks);
}