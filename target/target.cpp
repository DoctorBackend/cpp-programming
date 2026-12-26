#include <iostream>
#include <cassert>
#include <cstring>
#include <cmath>
#include <string>
#include <cctype>
#include <stack>
#include <list>
#include <chrono>

using namespace std;

#include "target.h"


// Print the six available numbers in a readable format.
ostream &operator<<(ostream &output, int number[]) {
  output << "(";
  for (int n=0; n<6; n++) {
    output << number[n];
    if (n<5)
      output << ",";
  }
  output << ")";
  return output;
}


// Convert a postfix expression into a normal infix expression.
string postfix_to_infix(string pf, int number[6]) {

  // Return "none" if no solution was found.
  if (pf == "none")
    return pf;

  stack<string> s;

  for (int i=0; pf[i]; i++) {

    // If the character is a digit, push its corresponding number.
    if (isdigit(pf[i])) {
      int idx = pf[i] - '1';
      assert(idx >=0 && idx < 6);
      s.push(to_string(number[idx]));
    } else {

      // For an operator, pop the two operands and combine them.
      string arg1 = s.top();
      s.pop();
      string arg2 = s.top();
      s.pop();

      // Add parentheses around intermediate expressions.
      s.push( (pf[i+1]?"(":"") + arg2 + pf[i] + arg1 + (pf[i+1]?")":"") );
    }
  }
  return s.top();
}


// Generate all possible expression shapes using the required number of operands.
void gen_shape(const char *start, int unused_vars, list<string> &candidates, int index = 0) {

  if (!index) {
    if (unused_vars == 1) {

      // Avoid adding a shape that already exists in the list.
      for (string c : candidates)
        if (c==start)
          return;

      candidates.push_back(start);
      return;
    }
  }

  if (!start[index])
    return;

  // Operators do not need to be replaced, so move to the next character.
  if (start[index] == 'O') {
    gen_shape(start, unused_vars, candidates, index + 1);
    return;
  }

  // For each N, either leave it unchanged or replace it with NNO.
  if (start[index] == 'N') {
    if (unused_vars > 1) {

      // Create a new shape with one additional operand and operator.
      char *next = new char[strlen(start) + 3];
      int n,p;

      // Copy the characters before the current N.
      for (n=0,p=0; n<index; n++,p++)
        next[n] = start[n];

      // Replace the current N with NNO.
      next[n++] = 'N';
      next[n++] = 'N';
      next[n++] = 'O';
      p++;

      // Copy the remaining characters.
      for (; start[p]; p++, n++)
        next[n] = start[p];

      next[n++] = '\0';

      // Recursively generate more shapes.
      gen_shape(next, unused_vars - 1, candidates, 0);

      delete [] next;
    }

    // Also consider leaving the current N unchanged.
    gen_shape(start, unused_vars, candidates, index + 1);
  }
}


// Return a list containing all valid shapes for the given number of operands.
list<string> gen_shape_list(int target_used) {
  list<string> candidates;
  gen_shape("N", target_used, candidates);
  return candidates;
}


// Check whether target appears within the first limit characters of str.
bool found_in(const char* str , int limit , char target)
{
    int count=0;

    while(str[count]!='\0')
    {
        // Check the character only if it is within the specified limit.
        if(str[count]==target && count<limit)
        {
            return true;
        }
        count++;
    }

    return false;
}


// Evaluate a postfix expression using the six available numbers.
// error_flag becomes true if the expression is invalid.
int evaluate(const char* str , const int numbers[] , bool& error_flag)
{
    error_flag = false;
    stack<int> result;
    int index=0;

    while(str[index]!='\0')
    {
        // If the character is a digit, push its corresponding number.
        if(isdigit(str[index]))
        {
            // Only digits 1 to 6 represent valid number positions.
            if(str[index]>'6')
            {
                error_flag=true;
                return 0;
            }

            result.push(numbers[str[index] - '1']);
        }
        else
        {
            // An operator requires two operands.
            if(result.empty())
            {
                error_flag=true;
                return 0;
            }

            // The first popped value is the right-hand operand.
            int number2=result.top();
            result.pop();

            if(result.empty())
            {
                error_flag=true;
                return 0;
            }

            // The second popped value is the left-hand operand.
            int number1=result.top();
            result.pop();

            // Perform the operation and push the result back.
            if(str[index]=='*')
            {
                result.push(number1*number2);
            }
            else if(str[index]=='/')
            {
                // Division by zero and division with a remainder are invalid.
                if(number2==0 || number1%number2!=0)
                {
                    error_flag=true;
                    return 0;
                }
                else
                {
                    result.push(number1/number2);
                }
            }
            else if(str[index]=='-')
            {
                result.push(number1-number2);
            }
            else if (str[index]=='+')
            {
                result.push(number1+number2);
            }
        }

        index++;
    }

    // A valid expression must leave exactly one result on the stack.
    if(result.empty())
    {
        error_flag = true;
        return 0;
    }

    int val = result.top();
    result.pop();

    // More than one remaining value means the expression is invalid.
    if(!result.empty())
    {
        error_flag = true;
        return 0;
    }

    return val;
}


// Generate all possible postfix expressions for a given shape.
// Each available number can be used at most once.
void gen_instances(const string& shape , int position , bool used[], string current , list<string>& instances)
{
    // Base case: the entire shape has been processed.
    if(position==shape.length())
    {
        instances.push_back(current);
        return ;
    }

    // If the current character is N, try every unused number.
    if(shape[position]=='N')
    {
        for(int i=0;i<6;i++)
        {
            if(!used[i])
            {
                // Mark the number as used before the recursive call.
                used[i]=true;

                // Add the selected number to the current expression.
                gen_instances(shape, position+1 , used , current+char('1'+i) , instances);

                // Backtrack: make the number available again.
                used[i]=false;
            }
        }
    }
    else if(shape[position] == 'O')
    {
        // Try all four possible operators.
        char operators[] = {'+', '-', '*', '/'};

        for(int i = 0; i < 4; i++)
        {
            gen_instances(shape, position + 1, used, current + operators[i], instances);
        }
    }
}


// Generate all possible postfix expressions for a given shape.
list<string> gen_instances_list(const char* shape)
{
    // Initially, none of the six numbers has been used.
    bool used[6]={false};
    list<string> instances;

    // Start recursive generation from the first character.
    gen_instances(shape, 0, used, "", instances);

    return instances;
}


// Find the expression whose result is closest to the target.
string find_solution(int target , int numbers[6] , int& achieved)
{
    // Start with a very large difference so the first valid result is accepted.
    int best_difference = 1000000000;
    string best_expression;

    // Try expressions using between one and six numbers.
    // Stop searching when an exact solution is found.
    for(int used=1;used<=6 && best_difference != 0 ;used++)
    {
        // Generate all possible shapes for this number of operands.
        list<string> shapes=gen_shape_list(used);

        for(string shape: shapes)
        {
            // Generate all possible expressions for the current shape.
            list<string> instances = gen_instances_list(shape.c_str());

            for(string expression : instances)
            {
                bool error_flag = false;

                // Evaluate the generated postfix expression.
                int value = evaluate(expression.c_str(), numbers, error_flag);

                // Ignore invalid expressions.
                if(!error_flag)
                {
                    // Calculate how far the result is from the target.
                    int difference = abs(target-value);

                    // Keep the expression if it is closer than the previous best.
                    if(difference<best_difference)
                    {
                        best_difference = difference;
                        best_expression = expression;
                        achieved = value;
                    }
                }

                // No need to check further expressions if the exact target is found.
                if(best_difference == 0)
                {
                    break;
                }
            }
        }
    }

    // Convert the best postfix expression into a readable infix expression.
    return postfix_to_infix(best_expression,numbers);
}