
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>
#include <cctype>
#include "solitaire.h"

using namespace std;

int main() 
{
  // Load the initial puzzle board.
  int height, width;
  char **puzzle = load_board("board.txt", height, width);
  assert(puzzle);

  // Display the initial puzzle board.
  cout << "Printing puzzle board:" << endl;
  print_board(puzzle, height, width);
  cout << endl;
  
  // Load three boards to test whether they are identical.
  int height1, width1;
  char **board1 = load_board("board1.txt", height1, width1);
  assert(board1);
  print_board(board1, height1, width1);
  
  int height2, width2;
  char **board2 = load_board("board2.txt", height2, width2);
  assert(board2);
  print_board(board2, height2, width2);

  int height3, width3;
  char **board3 = load_board("board3.txt", height3, width3);
  assert(board3);
  print_board(board3, height3, width3);
  
  // Check that all three boards have the same dimensions.
  assert(height2 == height1 && width2 == width1);
  assert(height3 == height1 && width3 == width1);

  cout << endl;

  // Compare the first and second boards.
  bool same = are_identical(board1, board2, height1, width1);
  cout << "Boards 1 and 2 are " << (same ? "" : "not ") << "identical." << endl << endl;

  // Compare the second and third boards.
  same = are_identical(board2, board3, height1, width1);
  cout << "Boards 2 and 3 are " << (same ? "" : "not ") << "identical." << endl << endl;

  // Free the memory used by the three boards.
  deallocate_2D_array(board1, height1);
  deallocate_2D_array(board2, height2);
  deallocate_2D_array(board3, height3);

  // Display the puzzle before attempting any moves.
  cout << "Starting from:" << endl;
  print_board(puzzle, height, width);
  cout << endl;

  // Try to perform the move D1S.
  cout << "Move D1S is";
  if (make_move(puzzle, "D1S", height, width)) 
  {
      cout << " valid" << endl;
      print_board(puzzle, height, width);
  } 
  else
  {    
      cout << " invalid" << endl;
  }
  cout << endl; 

  // Store several moves to test whether they are valid.
  const char *moves[] = { "D1S", "D0S", "F2W", "D2N", "A2E", NULL };

  // Try each move and display the board if the move is valid.
  for (int n=0; moves[n]; n++) 
  {
      cout << "Move " << moves[n] << " is";
      if (make_move(puzzle, moves[n], height, width)) 
      {
          cout << " valid" << endl;
          print_board(puzzle, height, width);
      } 
      else
      { 
          cout << " invalid" << endl;
      }
      cout << endl;      
  }

  // Free the memory used by the puzzle board.
  deallocate_2D_array(puzzle, height);

  // Load a starting board and its target board.
  int h,w;
  char **first = load_board("target5.txt", h, w);
  assert(first);
  char **second = load_board("solution.txt", h, w);
  assert(second);

  // Store the sequence of moves found by the search function.
  char sequence[512];

  // Search for a sequence of up to six moves that reaches the target.
  bool result = find_solution(first, second, h, w, sequence);

  if (result) 
    cout << "Success! Move sequence: " << sequence << endl;
  else
    cout << "No solution found" << endl;

  cout << endl;

  // Free the memory used by both boards.
  deallocate_2D_array(first, h);
  deallocate_2D_array(second, h);
  
  // Store the filenames of the initial board and all target boards.
  const char *filenames[] = { "board.txt", "target1.txt", "target2.txt", "target3.txt",
    "target4.txt", "target5.txt", "solution.txt", NULL };
  
  // Load the initial board that will be used for all searches.
  char **start = load_board(filenames[0], height, width);
  assert(start);

  // Try to reach each target board from the initial board.
  for (int n=1; filenames[n]; n++) {
    cout << "Attempting to reach target '" << filenames[n] << "'..." << endl;

    // Load the current target board.
    char **target = load_board(filenames[n], height, width);
    assert(target);
    
    // Store the sequence of moves found by the search.
    char solution[1024];

    // Search for a sequence of valid moves that reaches this target.
    bool success = find_solution(start, target, height, width, solution);
    
    if (success) {
      print_board(start, height, width);
      cout << "Target '" << filenames[n] << "' achieved!" << endl;
      cout << "Move sequence: " << solution << endl << endl;
    } else  {
      cout << "No solution found" << endl;
      return 0;
    }
    
    // Free the memory used by the current target board.
    deallocate_2D_array(target, height);
  }

  // Free the memory used by the initial board.
  deallocate_2D_array(start, height);

  return 0;
}
