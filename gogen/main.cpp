#include <iostream>
#include <cassert>
#include <cstdio>

#include "common.h"
#include "mask.h"
#include "gogen.h"

using namespace std;

int main()
{
    char **board, **words;

    // Load and display the initial board
    cout << "Loading board from 'board-easy.txt'... ";
    board = load_board("board-easy.txt");
    assert(board);
    cout << "Done!" << endl;

    print_board(board);
    cout << endl;

    // Load and display the word list
    cout << "Loading words from 'words-easy.txt'... ";
    words = load_words("words-easy.txt");
    assert(words);
    cout << "Done!" << endl;

    print_words(words);
    cout << endl;

    // Create a mask and mark two positions as possible
    Mask m(false);
    m.set_element(2, 4, true);
    m.set_element(4, 0, true);

    cout << "Here is a mask with " << m.count() << " element(s) set to true: " << endl;
    m.print();
    cout << endl;

    // Display all neighbouring positions of the selected cells
    Mask nbr_m = m.neighbourhood();

    cout << "Here is the 1-neighbourhood of the mask: " << endl;
    nbr_m.print();
    cout << endl;

    cout << "See mask.h header for other useful methods e.g." << endl;
    cout << "  intersect_with(...), union_with(...), etc." << endl << endl;

    // Find the positions of selected letters on the board
    int row, column;

    if (get_position(board, 'B', row, column))
    {
        cout << "'B' found in row " << row << ", column " << column << endl;
    }
    else
    {
        cout << "'B' could not be found" << endl;
    }

    if (get_position(board, 'O', row, column))
    {
        cout << "'O' found in row " << row << ", column " << column << endl;
    }
    else
    {
        cout << "'O' could not be found" << endl;
    }

    if (get_position(board, 'X', row, column))
    {
        cout << "'X' found in row " << row << ", column " << column << endl;
    }
    else
    {
        cout << "'X' could not be found" << endl;
    }

    cout << endl;

    // Check whether the supplied solutions satisfy the puzzle rules
    char **solution = load_board("solution-easy.txt");

    cout << "Solution in 'solution-easy.txt' is " << (valid_solution(solution, words) ? "valid" : "invalid") << "!" << endl << endl;

    delete_board(solution);

    solution = load_board("solution-wrong1.txt");

    cout << "Solution in 'solution-wrong1.txt' is " << (valid_solution(solution, words) ? "valid" : "invalid") << "!" << endl << endl;

    delete_board(solution);

    solution = load_board("solution-wrong2.txt");

    cout << "Solution in 'solution-wrong2.txt' is " << (valid_solution(solution, words) ? "valid" : "invalid") << "!" << endl << endl;

    delete_board(solution);

    // Initialise masks for X, E and R
    Mask x, e, r;

    update(board, 'X', x);
    cout << "Mask for 'X'" << endl;
    x.print();
    cout << endl;

    update(board, 'E', e);
    cout << "Mask for 'E'" << endl;
    e.print();
    cout << endl;

    update(board, 'R', r);
    cout << "Mask for 'R'" << endl;
    r.print();
    cout << endl;

    // Apply adjacency constraints between X and E (from BOXED)
    neighbourhood_intersect(x, e);

    cout << "After neighbourhood intersection, mask for 'E' is " << endl;
    e.print();
    cout << endl;

    // Apply adjacency constraints between E and R (from QUAVER)
    neighbourhood_intersect(e, r);

    cout << "After further neighbourhood intersection, mask for 'E' is " << endl;
    e.print();
    cout << endl;

    // Update E's position on the board if only one possibility remains
    update(board, 'E', e);

    cout << "Board is now " << endl;
    print_board(board);
    cout << endl;

    // Release memory allocated for the initial board and word list
    delete_board(board);
    delete_words(words);

    // List the puzzles to be tested
    const char *puzzle[] = {"easy", "medium", "hard", NULL};

    // Solve each puzzle
    for (int n = 0; puzzle[n]; n++) 
    {

        cout << "Trying to solve '" << puzzle[n] << "' puzzle:" << endl;

        char board_filename[512], words_filename[512], solution_filename[512];

        // Construct the filenames for the current puzzle
        sprintf(board_filename, "board-%s.txt", puzzle[n]);
        sprintf(words_filename, "words-%s.txt", puzzle[n]);
        sprintf(solution_filename, "mysolution-%s.txt", puzzle[n]);

        // Load the current board and its word list
        board = load_board(board_filename);
        words = load_words(words_filename);

        // Attempt to solve the puzzle
        if (solve_board(board, words)) 
        {
            cout << "Board solved! Solution: " << endl;

            print_board(board);

            // Save the completed board to a file
            save_board(board, solution_filename);
        }
        else 
        {
            cout << "Board could not be solved" << endl;
        }

        // Release memory before moving to the next puzzle
        delete_board(board);
        delete_words(words);

        cout << endl;
    }

    return 0;
}