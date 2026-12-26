#include <iostream>
#include <fstream>
#include <cstring>
#include <cassert>

using namespace std;

#include "river.h"

// Allocates a dynamic 2D array with the specified number of rows and columns.
char **allocate_2D_array(int rows, int columns) 
{
  char **m = new (nothrow) char *[rows];
  assert(m);

  for (int r=0; r<rows; r++) {
    m[r] = new (nothrow) char[columns];
    assert(m[r]);
  }

  return m;
}

// Releases all memory allocated for a dynamic 2D array.
void deallocate_2D_array(char **m, int rows) {
  for (int r=0; r<rows; r++)
    delete [] m[r];

  delete [] m;
}

// Creates an empty scene and initialises every position with a space.
char **create_scene() {
  char **scene = allocate_2D_array(SCENE_HEIGHT, SCENE_WIDTH);

  for (int i=0; i<SCENE_HEIGHT; i++) 
    for (int j=0; j<SCENE_WIDTH; j++)
      scene[i][j] = ' ';

  return scene;
}

// Frees the memory allocated for the scene.
void destroy_scene(char **scene) 
{
  deallocate_2D_array(scene, SCENE_HEIGHT);
}

// Prints the entire scene row by row.
void print_scene(char **scene) {
  for (int i=0; i<SCENE_HEIGHT; i++) {
    for (int j=0; j<SCENE_WIDTH; j++)
      cout << scene[i][j];

    cout << endl;
  }
}

// Removes newline and other non-printable characters from a string.
void filter(char *line) {
  while (*line) {
    if (*line >= ' ')
      line++;
    else 
      *line = '\0';
  }
}

// Reads a drawing from a file and inserts it into the scene at the given position.
bool add_to_scene(char **scene, int row, int col, const char *filename) 
{
  ifstream in(filename);

  // Return false if the drawing file cannot be opened.
  if (!in)
    return false;

  int start_col = col;
  char line[512];

  in.getline(line,512);
  filter(line);

  // Read the file one line at a time and copy its characters into the scene.
  while (!in.fail()) {
    for (int n=0; n<strlen(line); n++) {
      if (row >= SCENE_HEIGHT)
        return false;

      if (col >= SCENE_WIDTH)
        break;

      scene[row][col++] = line[n];
    }

    // Move to the next row and reset the starting column.
    row++;
    col = start_col;

    in.getline(line,512);
    filter(line);
  }

  return true;
}

// Returns a description corresponding to the supplied status code.
const char *status_description(int code) 
{
  switch(code) {
  case ERROR_INVALID_CANNIBAL_COUNT:
    return "Invalid cannibal count";
  case ERROR_INVALID_MISSIONARY_COUNT:
    return "Invalid missionary count";
  case ERROR_INVALID_MOVE:
    return "Invalid move";
  case ERROR_MISSIONARIES_EATEN:
    return "The missionaries have been eaten! Oh dear!";
  case ERROR_INPUT_STREAM_ERROR:
    return "Unexpected input stream error";
  case ERROR_BONUS_NO_SOLUTION:
    return "No solution";
  case VALID_GOAL_STATE:
    return "Problem solved!";
  case VALID_NONGOAL_STATE:
    return "Valid state, everything is OK!";
  }

  return "Unknown error";
}

// Draws an image and reports an error if the drawing operation fails.
static bool draw(char **scene, int row, int col, const char *filename)
{
  bool ok = add_to_scene(scene, row, col, filename);

  if (!ok)
  {
    cerr << "Failed to draw " << filename << " at row " << row
         << ", col " << col << endl;
  }

  return ok;
}

// Creates the river scene according to the positions of the people and the boat.
char** make_river_scene(const char* left, const char* boat)
{
  // Check that both input strings are valid and within the expected lengths.
  if (left == nullptr || boat == nullptr ||
      strlen(left) > 7 || strlen(boat) > 2)
    return nullptr;

  int leftbank_missionary_count = 0;
  int leftbank_cannibal_count = 0;
  int boat_missionary_count = 0;
  int boat_cannibal_count = 0;
  int boat_position_count = 0;

  // Count missionaries, cannibals and the boat marker on the left bank.
  for (int i = 0; left[i] != '\0'; i++)
  {
    if (left[i] == 'M') leftbank_missionary_count++;
    else if (left[i] == 'C') leftbank_cannibal_count++;
    else if (left[i] == 'B') boat_position_count++;
    else return nullptr;
  }

  // Count the missionaries and cannibals inside the boat.
  for (int i = 0; boat[i] != '\0'; i++)
  {
    if (boat[i] == 'M') boat_missionary_count++;
    else if (boat[i] == 'C') boat_cannibal_count++;
    else return nullptr;
  }

  // Calculate the remaining missionaries and cannibals on the right bank.
  int rightbank_missionary_count = 3 - leftbank_missionary_count - boat_missionary_count;
  int rightbank_cannibal_count = 3 - leftbank_cannibal_count - boat_cannibal_count;

  // Reject multiple boat markers or negative population counts.
  if (boat_position_count > 1 || rightbank_missionary_count < 0 ||
      rightbank_cannibal_count < 0)
  {
    return nullptr;
  }

  // Select the boat and passenger positions according to the boat's location.
  bool is_in_left_boat = boat_position_count == 1;
  int boat_col = is_in_left_boat ? 19 : 36;
  int passenger_col = is_in_left_boat ? 22 : 39;

  // Allocate an empty scene.
  char** scene = create_scene();

  // Draw the two river banks, the sun and the river.
  bool ok = draw(scene, 0, 0, "bank.txt") &&
            draw(scene, 0, 53, "bank.txt") &&
            draw(scene, 3, 30, "sun.txt") &&
            draw(scene, 19, 19, "river.txt");

  // Draw the missionaries on the left bank.
  for (int i = 0; ok && i < leftbank_missionary_count; i++)
  {
    ok = draw(scene, 2, 1 + i * 6, "missionary.txt");
  }

  // Draw the cannibals on the left bank.
  for (int i = 0; ok && i < leftbank_cannibal_count; i++)
  {
    ok = draw(scene, 11, 1 + i * 6, "cannibal.txt");
  }

  // Draw the missionaries on the right bank.
  for (int i = 0; ok && i < rightbank_missionary_count; i++)
  {
    ok = draw(scene, 2, 54 + i * 6, "missionary.txt");
  }

  // Draw the cannibals on the right bank.
  for (int i = 0; ok && i < rightbank_cannibal_count; i++)
  {
    ok = draw(scene, 11, 54 + i * 6, "cannibal.txt");
  }

  // Draw the boat at its current position.
  ok = ok && draw(scene, 17, boat_col, "boat.txt");

  // Draw the missionaries inside the boat.
  for (int i = 0; ok && i < boat_missionary_count; i++)
  {
    ok = draw(scene, 11, passenger_col + i * 6, "missionary.txt");
  }

  // Draw the cannibals after the missionaries inside the boat.
  for (int i = 0; ok && i < boat_cannibal_count; i++)
  {
    ok = draw(scene, 11, passenger_col +
              (boat_missionary_count + i) * 6, "cannibal.txt");
  }

  // Release the allocated memory if any drawing operation fails.
  if (!ok)
  {
    destroy_scene(scene);
    return nullptr;
  }

  return scene;
}

// Counts the missionaries, cannibals and boat markers in a string.
// Returns false if an invalid character or more than one boat marker is found.
bool count_people(const char* text, int& missionary_count,
                  int& cannibal_count, int& boat_count)
{
  // Initialise all counters before starting.
  missionary_count = cannibal_count = boat_count = 0;

  // Examine each character and update the corresponding counter.
  for (int i = 0; text[i] != '\0'; i++)
  {
    if (text[i] == 'M')
      missionary_count++;
    else if (text[i] == 'C')
      cannibal_count++;
    else if (text[i] == 'B')
    {
      boat_count++;

      // Only one boat marker is allowed.
      if (boat_count > 1)
        return false;
    }
    else
      return false;
  }

  return true;
}

// Creates a scene, displays it and releases its allocated memory.
bool show_scene(const char* left, const char* boat)
{
  char** scene = make_river_scene(left, boat);

  // Return false if the scene could not be created.
  if (scene == nullptr)
    return false;

  print_scene(scene);
  destroy_scene(scene);

  return true;
}

// Performs a crossing and updates the left-bank string after unloading.
int perform_crossing(char* left, const char* target)
{
  // Check that both input pointers are valid.
  if (left == nullptr || target == nullptr)
  {
    return ERROR_INVALID_MOVE;
  }

  // Check that the boat contains one or two passengers and the left string
  // does not exceed the maximum possible length.
  if (strlen(target) < 1 || strlen(target) > 2 || strlen(left) > 7)
  {
    return ERROR_INVALID_MOVE;
  }

  int left_missionary_count, left_cannibal_count, left_boat_count;
  int target_missionary_count, target_cannibal_count, target_boat_count;

  // Count the people in both strings and validate their characters.
  if (!count_people(left, left_missionary_count, left_cannibal_count, left_boat_count) ||
      !count_people(target, target_missionary_count, target_cannibal_count, target_boat_count) ||
      left_boat_count > 1 || target_boat_count > 0 ||
      left_missionary_count > 3 || left_cannibal_count > 3)
  {
    return ERROR_INVALID_MOVE;
  }

  // Calculate the number of people currently on the right bank.
  int right_missionary_count = 3 - left_missionary_count;
  int right_cannibal_count = 3 - left_cannibal_count;

  // Temporary string used to construct the new left-bank state.
  // The original string remains unchanged until the crossing is completed.
  char temp_left[8];

  if (left_boat_count == 1)
  {
    // Check that the selected passengers are available on the left bank.
    if (target_missionary_count > left_missionary_count)
      return ERROR_INVALID_MISSIONARY_COUNT;

    if (target_cannibal_count > left_cannibal_count)
      return ERROR_INVALID_CANNIBAL_COUNT;

    int i = 0;
    int remove_m = target_missionary_count;
    int remove_c = target_cannibal_count;

    // Remove the selected passengers while copying all other characters
    // into temp_left.
    for (int j = 0; left[j] != '\0'; j++)
    {
      if (left[j] == 'M' && remove_m > 0)
      {
        remove_m--;
      }
      else if (left[j] == 'C' && remove_c > 0)
      {
        remove_c--;
      }
      else
      {
        temp_left[i] = left[j];
        i++;
      }
    }

    // Add the null terminator to complete the temporary string.
    temp_left[i] = '\0';
  }
  else
  {
    // Check that the selected passengers are available on the right bank.
    if (target_missionary_count > right_missionary_count)
      return ERROR_INVALID_MISSIONARY_COUNT;

    if (target_cannibal_count > right_cannibal_count)
      return ERROR_INVALID_CANNIBAL_COUNT;

    // The passengers are returning to the left, so keep the existing string.
    strcpy(temp_left, left);
  }

  // Display the scene after the passengers have entered the boat.
  if (!show_scene(temp_left, target))
  {
    return ERROR_INVALID_MOVE;
  }

  if (left_boat_count == 1)
  {
    // The boat moves from the left bank to the right bank.
    // Find the position of B in the temporary string.
    int i = 0;
    while (temp_left[i] != 'B' && temp_left[i] != '\0')
    {
      i++;
    }

    // Remove B by shifting the remaining characters one position to the left.
    if (temp_left[i] == 'B')
    {
      int j = i;
      while (temp_left[j] != '\0')
      {
        temp_left[j] = temp_left[j + 1];
        j++;
      }
    }
  }
  else
  {
    // The boat moves from the right bank to the left bank.
    // Append B to the temporary string.
    int i = strlen(temp_left);
    temp_left[i] = 'B';
    temp_left[i + 1] = '\0';
  }

  // Display the scene after the boat has crossed the river.
  if (!show_scene(temp_left, target))
  {
    return ERROR_INVALID_MOVE;
  }

  // Add returning passengers to the left bank after the boat arrives.
  if (left_boat_count == 0)
  {
    strcat(temp_left, target);
  }

  // Display the scene after the passengers have left the boat.
  if (!show_scene(temp_left, ""))
  {
    return ERROR_INVALID_MOVE;
  }

  // Update the original left-bank string with the completed crossing.
  strcpy(left, temp_left);

  int final_left_m = 0;
  int final_left_c = 0;

  // Count the missionaries and cannibals remaining on the left bank.
  for (int i = 0; left[i] != '\0'; i++)
  {
    if (left[i] == 'M')
    {
      final_left_m++;
    }
    else if (left[i] == 'C')
    {
      final_left_c++;
    }
  }

  // Calculate the number of missionaries and cannibals on the right bank.
  int final_right_m = 3 - final_left_m;
  int final_right_c = 3 - final_left_c;

  // Check whether cannibals outnumber missionaries on either bank.
  // Missionaries are safe if there are none on that bank.
  if ((final_left_c > final_left_m && final_left_m > 0) ||
      (final_right_c > final_right_m && final_right_m > 0))
  {
    return ERROR_MISSIONARIES_EATEN;
  }

  // Check whether everyone has reached the right bank.
  if (strlen(left) == 0)
  {
    return VALID_GOAL_STATE;
  }

  // The crossing was valid, but the goal state has not yet been reached.
  return VALID_NONGOAL_STATE;
}

// Runs the game by repeatedly asking the user to enter the passengers.
int play_game()
{
  // Set the initial positions of all people and the boat.
  char left[] = "CCCMMMB";
  char target[3];

  // Create and display the initial scene.
  char** scene = make_river_scene(left, "");

  if (scene == nullptr)
  {
    return ERROR_INVALID_MOVE;
  }

  print_scene(scene);
  destroy_scene(scene);

  // Continue accepting crossings until a final status is returned.
  while (true)
  {
    cout << "Enter the passengers to cross (M/C):";
    cin >> target;

    // Check for an input stream error.
    if (cin.fail())
    {
      return ERROR_INPUT_STREAM_ERROR;
    }

    // Perform the requested crossing.
    int result = perform_crossing(left, target);

    // Stop if the game is solved or an error occurs.
    if (result != VALID_NONGOAL_STATE)
    {
      return result;
    }
  }
}