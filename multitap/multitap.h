#ifndef MULTITAP_H
#define MULTITAP_H

#include <fstream>


int encode_character(const char ch , char* multitap);

bool is_same_digit(char letter1 , char letter2);

char char_converter(char ch);

void encode(const char* plaintext ,char* multitap);

void decode_sequence(char digit , int count, bool uppercaseflag, char& letter);

void decode(std::istream& in , std::ostream& out);

#endif