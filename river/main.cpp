#include <iostream>
#include <cstring>
#include <cassert>

#include "river.h"

using namespace std;

int main()
{
  // Display the initial message and create an empty scene.
  cout << "Breakfast time!" << endl;
  char **scene = create_scene();

  // Add the sun, two cannibals, two missionaries and the pot to the scene.
  add_to_scene(scene, 2, 24, "sun.txt");
  add_to_scene(scene, 14, 45, "cannibal.txt");
  add_to_scene(scene, 14, 9, "cannibal.txt");
  add_to_scene(scene, 8, 25, "missionary.txt");
  add_to_scene(scene, 8, 30, "missionary.txt");
  add_to_scene(scene, 12, 20, "pot.txt");

  // Display the scene and release its allocated memory.
  print_scene(scene);
  destroy_scene(scene);

  cout << "Recreating Figure 2: " << endl;

  // Recreate and display the scene shown in Figure 2.
  cout << "The scene shown in Figure 2:" << endl;
  scene = make_river_scene("CM", "MM");
  print_scene(scene);
  destroy_scene(scene);

  // Display the initial river-crossing state.
  cout << "The initial state: " << endl;
  scene = make_river_scene("BCCCMMM", "");
  print_scene(scene);
  destroy_scene(scene);

  // Test a crossing with two missionaries from the left bank.
  char left[10] = "MMMB";
  int result = perform_crossing(left, "MM");

  // Display the crossing result and the updated left-bank state.
  cout << status_description(result) << endl << endl;
  cout << "After crossing left = " << left << endl;

  // Start the interactive river-crossing game.
  result = play_game();

  // Display the final game result.
  cout << "The game ended as follows: " << status_description(result) << endl;

  return 0;
}