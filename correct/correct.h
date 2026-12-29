#ifndef CORRECT_H
#define CORRECT_H

void ascii_to_binary( char letter, char *output);

char binary_to_ascii( char *binary);

void text_to_binary(const char* str , char* output);

void binary_to_text(const char binary[] , char text[]);

void add_error_correction(const char data[] , char correct[]);

char parity(char number);

int binary_to_digit(char arr[]);

int decode( char received[] , char decoded[]);


#endif