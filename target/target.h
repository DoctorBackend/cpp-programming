#ifndef TARGET_H
#define TARGET_H

#include <iostream>
#include <string>
#include <list>

using namespace std;

// Uncomment this line to run only the simplified test cases.
//#define SIMPLE_TEST


// Print the six available numbers.
ostream &operator<<(ostream &output, int number[]);


// Convert a postfix expression into a normal infix expression.
string postfix_to_infix(string pf, int number[6]);


// Generate all possible expression shapes using the specified number of operands.
list<string> gen_shape_list(int target_used);


// Check whether a character appears within the first limit characters of a string.
bool found_in(const char* str , int limit , char target);


// Evaluate a postfix expression and indicate whether an error occurred.
int evaluate(const char* str , const int numbers[] , bool& error_flag);


// Recursively generate all possible expressions for a given shape.
void gen_instances(const string& shape , int position , bool used[], string current , list<string>& instances);


// Return a list containing all generated expressions for a given shape.
list<string> gen_instances_list(const char* shape);


// Find the expression that produces the closest result to the target.
// Store the achieved result through the reference parameter.
string find_solution(int target , int numbers[6] , int& achieved);

#endif