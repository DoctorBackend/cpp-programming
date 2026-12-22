#ifndef SOLITAIRE_H
#define SOLITAIRE_H

char **allocate_2D_array(int rows, int columns);

void deallocate_2D_array(char **m, int rows);

char **load_board(const char *filename, int &height, int &width);

void print_board(char **board, int height, int width);


bool are_identical (char** first , char** second , int height , int width);

bool make_move(char** board , const char* move , int height , int length);

bool search_solution(char** begin , char** end , int height , int width , char* solution , int depth);

bool find_solution(char** begin , char** end , int height , int width , char* solution);

#endif