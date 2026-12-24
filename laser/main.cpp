#include <iostream>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <cassert>
#include "laser.h"

using namespace std;


// Display whether a test condition is correct or incorrect
void check(bool condition) {
    cout << " [";
    if (!condition)
        cout << "in";
    cout << "correct]" << endl;
}


int main() {

    int height, width, row;


    // Load and display the biscuit board
    cout << "Loading board from 'biscuit.txt'... ";
    char **board = load_board("biscuit.txt", height, width);
    assert(board);

    cout << "Done!" << endl << "Printing board..." << endl;
    print_board(board, height, width);
    cout << "Done!" << endl << endl;


    // Test whether the laser can be found
    bool success = find_laser(board, height, width, row);

    if (!success)
        cout << "Laser could not be found!" << endl;
    else
        cout << "Laser found at start of row " << row;

    check(row == 2);
    cout << endl;


    // Test whether the mirror label is identified correctly
    char mylabel = mirror_label(board, height, width, 2, 15);
    assert(mylabel == 'B');


    // Coordinates of mirrors and positions that should not contain labels
    int coords[][2] = {
        {2, 15}, {4, 7}, {7, 24}, {9, 15}, {4, 24}, {5, 3}
    };

    // Expected labels at the corresponding coordinates
    char expected[] = {'B', 'C', 'S', 'T', '\0', '\0'};

    // Check the label at each specified position
    for (int n = 0; n < 6; n++) {
        cout << "The mirror label at ("
             << setw(2) << coords[n][0] << ", "
             << setw(2) << coords[n][1] << ") is ";

        char label = mirror_label(
            board, height, width, coords[n][0], coords[n][1]
        );

        if (label != '\0')
            cout << label;
        else
            cout << "(no label or not mirror)";

        check(label == expected[n]);
    }

    cout << endl;


    // Release the memory allocated for the first board
    deallocate_2D_array(board, height);


    // Load the board again to test the laser shooting function
    board = load_board("biscuit.txt", height, width);
    assert(board);

    char message[512];
    int last_row, last_col;

    // Shoot the laser and store its message and final coordinates
    success = shoot(board, height, width, message, last_row, last_col);

    print_board(board, height, width);

    // Check the expected result for biscuit.txt
    assert(success == true);
    assert(last_row == 9 && last_col == 31);

    deallocate_2D_array(board, height);


    // Store the expected results for the different shooting tests
    struct TestCase {
        char filename[512];
        char message[512];
        bool success;
        int coordinates[2];
    };

    TestCase tests[4] = {
        {"biscuit.txt", "BISCUIT", true, {9, 31}},
        {"biscuit-plan.txt", "BIS", false, {4, 24}},
        {"happynewyear.txt", "HAPPYNEWYEAR", true, {13, 35}},
        {"happynewyear-plan.txt", "HAP", false, {6, 28}}
        };


    // Test the shoot function using all four test boards
    for (int n = 0; n < 4; n++) {

        cout << "Loading board from '" << tests[n].filename << "'...";

        board = load_board(tests[n].filename, height, width);
        assert(board);

        cout << " Done." << endl;

        cout << "[" << tests[n].filename << "] Shooting laser..." << endl;

        char message[512];
        int lr = 0, lc = 0;

        // Shoot the laser and collect the results
        success = shoot(board, height, width, message, lr, lc);

        print_board(board, height, width);

        // Check whether the collected message is correct
        cout << "[" << tests[n].filename
             << "] message is \"" << message << "\"";

        check(!strcmp(message, tests[n].message));

        // Check the returned success value
        cout << "[" << tests[n].filename
             << "] return value is " << (success ? "true" : "false");

        check(success == tests[n].success);

        // Check the final laser coordinates
        cout << "[" << tests[n].filename
             << "] final coordinates are ("
             << setw(2) << lr << ", " << setw(2) << lc << ")";

        check(lr == tests[n].coordinates[0] &&
              lc == tests[n].coordinates[1]);

        cout << endl;

        // Release memory before loading the next board
        deallocate_2D_array(board, height);
    }


    int lr, lc;


    // Load the biscuit plan board and test the recursive solver
    cout << "Loading board from 'biscuit-plan.txt'... ";

    board = load_board("biscuit-plan.txt", height, width);
    assert(board);

    cout << "Done!" << endl;

    cout << "Solving...";

    // Try to find a board configuration that produces the target message
    success = solve(board, height, width, "BISCUIT");

    cout << " Done!" << endl;

    print_board(board, height, width);

    // Display whether a solution was found
    cout << (success ? "Solved!" : "No solution!");
    check(success);


    // Test whether the solved board produces the correct message and coordinates
    cout << "Conducting shooting test...";

    success = shoot(board, height, width, message, lr, lc);

    check(success && lr == 9 && lc == 31 &&
          !strcmp(message, "BISCUIT"));

    print_board(board, height, width);

    deallocate_2D_array(board, height);

    cout << endl;


    // Load the happynewyear plan board and test the recursive solver
    cout << "Loading board from 'happynewyear-plan.txt'... ";

    board = load_board("happynewyear-plan.txt", height, width);
    assert(board);

    cout << "Done!" << endl;

    cout << "Solving...";

    // Find a configuration that produces HAPPYNEWYEAR
    success = solve(board, height, width, "HAPPYNEWYEAR");

    cout << " Done!" << endl;

    print_board(board, height, width);

    // Display whether a solution was found
    cout << (success ? "Solved!" : "No solution!");
    check(success);


    // Test the final board by shooting the laser again
    cout << "Conducting shooting test...";

    success = shoot(board, height, width, message, lr, lc);

    check(success && lr == 13 && lc == 35 &&
          !strcmp(message, "HAPPYNEWYEAR"));

    print_board(board, height, width);

    // Release the memory allocated for the final board
    deallocate_2D_array(board, height);

    cout << endl;


    return 0;
}