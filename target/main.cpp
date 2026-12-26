#include <iostream>
#include <cassert>
#include <cstring>
#include <string>
#include <cctype>
#include <stack>
#include <list>
#include <chrono>

using namespace std;

#include "target.h"


// Verify that the infix expression evaluates to the claimed result using bc.
bool verify_achieved(string expression, int claimed) {
  char cmd[512];

  // Send the expression to the bc calculator.
  sprintf(cmd, "echo '%s' | bc -l", expression.c_str());

  FILE *fp = popen(cmd, "r");
  assert(fp);

  double result;

  // Read the calculated result.
  int read = fscanf(fp, " %lg ", &result);
  assert(read == 1);

  pclose(fp);

  // Check that the result is an integer and matches the claimed value.
  int result_int = result;
  assert(result_int - result < 0.0001);

  return (result_int == claimed);
}


int main() {

  // Test conversion from postfix notation to infix notation.
  cout << "postfix_to_infix(...):" << endl;
  {
    int numbers[6] = { 25, 1, 5, 9, 4, 10 };
    string infix = postfix_to_infix("12+45-*", numbers);

    cout << "12+45-* over " << numbers
         << " as an infix expression is " << infix << endl;
    cout << endl;
  }


  // Display all possible shapes for one to four operands.
  for (int n=1; n<=4; n++) {
    cout << "gen_shape_list(" << n << "):" << endl;

    list<string> shapes = gen_shape_list(n);

    for (string s : shapes)
      cout << s << endl;

    cout << endl;
  }


  // Test found_in().
  #ifdef SIMPLE_TEST
  {
    bool found = found_in("12+45-*", 3, '2');

    cout << "'2' is" << (found ? "" : " not")
         << " found in first 3 characters of 12+45-*" << endl;
  }
  #else
  {
    // Define the input values and expected results for each test.
    struct Q1Test {
      const char *str;
      int limit;
      char target;
      bool expected;
    };

    Q1Test tests[4] = {
      { "12+45-*",   3, '2', true },
      { "12+45-*",   4, '5', false },
      { "12-456/+*", 7, '3', false },
      { "12-456/+*", 7, '6', true }
    };

    // Run all four tests and compare actual results with expected results.
    for (int n=0; n<4; n++) {
      bool found = found_in(tests[n].str,tests[n].limit,tests[n].target);

      cout << "'" << tests[n].target << "' is" << (found ? "" : " not")
           << " found in first " << tests[n].limit << " characters of "
           << tests[n].str << " "
           << (found == tests[n].expected ? "[expected]" : "[unexpected]")
           << endl;
    }
  }
  #endif

  cout << endl;


  // Test evaluate().
  #ifdef SIMPLE_TEST
  {
    int numbers[6] = { 25, 1, 5, 9, 4, 10 };
    bool error_flag;

    int result = evaluate("12+45-*", numbers, error_flag);

    cout << "Evaluating \"12+45-*\" over " << numbers << " gives ";

    if (error_flag)
      cout << "error" << endl;
    else
      cout << result << endl;
  }
  #else
  {
    int numbers[6] = { 25, 1, 5, 9, 4, 10 };
    bool error_flag;

    // Define postfix expressions and their expected results.
    struct Q2Test {
      const char *postfix;
      int result;
      bool error_flag;
    };

    Q2Test tests[9] = {
      { "4", 9, false },
      { "12+", 26, false},
      { "63/", 2, false},
      { "12+45-*",  130, false },
      { "13-6*4+5*", 836, false },
      { "425163/-*+*", 837, false },
      { "14/", 0, true }, // Division with a remainder.
      { "635+4-/", 0, true}, // Attempted division by zero.
      { "56**+", 0, true} // Stack underflow.
    };

    // Evaluate each expression and compare the result with the expected value.
    for (int n=0; n<9; n++) {
      int result = evaluate(tests[n].postfix, numbers, error_flag);

      cout << "Evaluating \"" << tests[n].postfix << "\" over "
           << numbers << " gives ";

      if (error_flag)
        cout << "error" << " ";
      else
        cout << result << " ";

      cout << ((error_flag && tests[n].error_flag)
               || (tests[n].result==result) ?
               "[expected]" : "[unexpected]") << endl;
    }
  }
  #endif

  cout << endl;


  // Test gen_instances_list().
  #ifdef SIMPLE_TEST
  {
    cout << "Generating all instances matching shape \"N\":" << endl;

    list<string> instances = gen_instances_list("N");

    for (string i:instances)
      cout << i << endl;

    cout << instances.size() << " total instances." << endl << endl;
  }

  {
    cout << "Generating all instances matching shape \"NNO\":" << endl;

    list<string> instances = gen_instances_list("NNO");

    for (string i:instances)
      cout << i << endl;

    cout << instances.size() << " total instances." << endl << endl;
  }
  #else
  {
    // Define the shapes, expected numbers of instances and display settings.
    struct Q3Test {
      const char *shape;
      int instances;
      bool display_instances;
    };

    Q3Test tests[4] = {
      { "N", 6, true},
      { "NNO", 120, false }, // Change false to true to display instances.
      { "NNNOO", 1920, false },
      { "NNONNOO", 23040, false }
    };

    // Generate instances for each shape and check the total count.
    for (int n=0; n<4; n++) {
      cout << "Generating all instances matching shape \""
           << tests[n].shape << "\":" << endl;

      list<string> instances = gen_instances_list(tests[n].shape);

      // Display individual instances only when requested.
      if (tests[n].display_instances) {
        for (string i:instances)
          cout << i << endl;
      } else {
        cout << "(instances not displayed)" << endl;
      }

      // Compare the generated count with the expected count.
      cout << instances.size() << " total instances. "
           << (tests[n].instances == (int) instances.size() ?
               "[expected]" : "[unexpected]") << endl << endl;
    }
  }
  #endif


  // Test find_solution().
  #ifdef SIMPLE_TEST
  {
    int numbers[6] = { 25, 1, 5, 9, 4, 10 };
    int achieved;
    int target = 101;

    cout << "Aiming for " << target << " using " << numbers << ": " << endl;

    string result = find_solution(target, numbers, achieved);

    cout << result << endl;
    cout << "Achieved = " << achieved << ", diff = "
         << abs(target-achieved) << endl << endl;

    // Verify that the returned expression produces the claimed result.
    assert(verify_achieved(result, achieved));
  }

  {
    int numbers[6] = { 25, 1, 5, 9, 4, 10 };
    int achieved;
    int target = 836;

    cout << "Aiming for " << target << " using " << numbers << ": " << endl;

    // Measure how long the search takes.
    const auto start = chrono::steady_clock::now();

    string result = find_solution(target, numbers, achieved);

    cout << result << endl;

    const auto end = chrono::steady_clock::now();
    double elapsed_seconds = chrono::duration<double>(end - start).count();

    cout << "Achieved = " << achieved
         << ", diff = " << abs(target-achieved)
         << " in " << elapsed_seconds << " seconds" << endl << endl;

    // Verify the returned expression.
    assert(verify_achieved(result, achieved));
  }
  #else
  {
    // Define the available numbers, target values and ideal differences.
    struct Q4Test {
      int numbers[6];
      int target;
      int ideal_diff;
    };

    Q4Test tests[6] = {
      { { 25, 1,  5, 9, 4, 10 }, 101, 0},
      { { 25, 1,  5, 9, 4, 10 }, 836, 0},
      { { 25, 1,  5, 9, 4, 10 }, 838, 1},
      { { 75, 6, 10, 3, 5,  4 }, 277, 0},
      { { 25, 6,  3, 3, 7, 50 }, 712, 0},
      { { 25, 7,  4, 3, 1,  1 }, 917, 3}
    };

    // Run each test and measure the time taken to find a solution.
    for (int n=0; n<6; n++) {
      int achieved;

      cout << "Aiming for " << tests[n].target
           << " using " << tests[n].numbers << ": " << endl;

      const auto start = chrono::steady_clock::now();

      string result = find_solution(tests[n].target, tests[n].numbers, achieved);

      cout << result << endl;

      const auto end = chrono::steady_clock::now();
      double elapsed_seconds = chrono::duration<double>(end - start).count();

      // Display the achieved result and compare its difference with the ideal.
      cout << "Achieved = " << achieved
           << ", diff = " << abs(tests[n].target-achieved) << " ";

      cout << ((abs(tests[n].target-achieved) == tests[n].ideal_diff) ?
               "[expected]" : "[unexpected]") << " ";

      // Independently verify the returned expression using bc.
      cout << (verify_achieved(result, achieved) ?
               "[verified]" : "[unverified]") << endl;

      cout << "Time taken: " << elapsed_seconds << " seconds" << endl;
      cout << endl;
    }
  }
  #endif

  return 0;
}