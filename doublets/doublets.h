#ifndef DOUBLETS_H
#define DOUBLETS_H

bool dictionary_search(const char *word);

bool valid_step(const char* current_word , const char* next_word);

bool display_chain(const char* chain[] , std::ostream& out);

bool already_exists_in_chain(const char* word , const char* words);

bool valid_chain(const char* chain[]);

bool find_chain(const char* start_word , const char* target_Word , const char** answer_chain , int max_steps);

#endif

/* add your function prototypes here */
