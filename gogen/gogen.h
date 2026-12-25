#ifndef GOGEN_H
#define GOGEN_H

char **load_board(const char *filename);

bool save_board(char **board, const char *filename);

void print_board(char **board);

char **load_words(const char *filename);

void print_words(char **words);

void delete_board(char **board);

void delete_words(char **words);

bool get_position(char** board , char ch , int& row , int& column);

bool appears_once(char** board , char ch);

bool valid_solution(char** board , char** words);


void update(char** board , char ch , Mask& mask );

void neighbourhood_intersect(Mask& e, Mask& r);

void refine_masks(char** words, Mask masks[]);

bool solve_board_recursively(char** board , char** words , Mask masks[]);

bool solve_board(char** board , char** words);

#endif