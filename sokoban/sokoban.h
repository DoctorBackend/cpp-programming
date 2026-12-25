#ifndef SOKOBAN_H
#define SOKOBAN_H

#define SIMPLE_TEST
#define ANIMATE_SOLUTION

#define SCREEN_HEIGHT 25
#define MAX_SOLUTION_LENGTH 12800

#include <cstdint>

char **load_level(const char *filename, int &height, int &width);

void deallocate_2D_array(char **array, int rows);

void print_level(char **level, int height, int width);

std::uint64_t level_hash(char **level, int height, int width);

#ifdef ANIMATE_SOLUTION
void animate_solution(char **level, int height, int width, const char *solution);
#endif

int goal_squares_without_boxes(char **level, int height, int width);

bool find_player(char **level, int height, int width, int &row, int &column);

bool make_move(char **level, int height, int width, char dir, bool &is_push);

bool solve_level(char** level, int height , int width , char* solution);

#endif