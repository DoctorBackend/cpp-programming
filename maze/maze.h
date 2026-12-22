#ifndef MAZE_H
#define MAZE_H

char **allocate_2D_array(int rows, int columns)

void deallocate_2D_array(char **m, int rows);

char **load_maze(const char *filename, int &height, int &width);

void print_maze(char **m, int height, int width);

bool find_marker(char ch ,  char** maze , int height , int width , int& row , int& column);

bool valid_solution(const char* path , char** maze , int height , int width);

bool find_path_recursively(char** maze , int height , int width , int start_row , int start_column , int end_row , int end_column , char* path);

const char* find_path(char** maze , int height , int width , char start , char end);

#endif