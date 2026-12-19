#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

#include "darts.h"

/* helper function for testing purposes only */
template <typename T>
string normalise(const T& value) {
  if constexpr (is_same_v<T, std::string>) 
    return value;
  else if constexpr (is_same_v<T, const char*> ||
		       is_same_v<T, char*>) 
    return value ? std::string(value) : "";
  else
    static_assert(false, "Unsupported return type");
}

int main() {

  cout << "====================== Question 1 ======================" << endl << endl;
  
#ifdef SIMPLE_TEST
  cout << "S11 scores " << score("S11") << endl;
  cout << "D16 scores " << score("D16") << endl;
  cout << "T20 scores " << score("T20") << endl;
  cout << "DB scores " << score("DB") << endl;
#else
  {
    struct Q1Test {
      const char *str;
      int result;
    };
    Q1Test tests[8] = {
      {"T20", 60 },
      {"T3", 9 },
      {"S17", 17 },
      {"S5", 5 },
      {"D19", 38 },
      {"D9", 18 },
      {"DB", 50 },
      {"SB", 25 },
    };
    for (int n=0; n<8; n++) {
      int result = score ( tests[n].str );
      cout << setw(3) << tests[n].str << " scores " << setw(2) << result << " ";
      cout << ((result == tests[n].result) ? "[expected]" : "[unexpected]")
	   << endl;
    }
  }
#endif
  cout << endl;
  cout << "====================== Question 2 ======================" << endl << endl;

#ifdef SIMPLE_TEST
  cout << "Last dart in T20 S17 D12 is " << last_in("T20 S17 D12") << endl;
  cout << "Last dart in T20 T20 T20 T20 T20 T20 DB T17 D20 is " <<
    last_in("T20 T20 T20 T20 T20 T20 DB T17 D20") << endl;
#else
    {
      struct Q2Test {
	const char *str;
	string expected;
      };
      Q2Test tests[4] = {
	{"D20", "D20"},
	{"T19 S5 D8", "D8"},
	{"T20 S3 D16", "D16" },
	{"T20 T20 T20 T20 T20 T20 DB T17 D20", "D20"},
      };
      for (int n=0; n<4; n++) {
	auto raw = last_in(tests[n].str);
	string result = normalise(raw);
	cout << "Last dart in " << tests[n].str << " is " << result << " ";
	cout << ((result == tests[n].expected) ? "[expected]" : "[unexpected]")
	     << endl;
      }
    }    
#endif
    cout << endl;

    cout << "====================== Question 3 ======================" << endl << endl;

#ifdef SIMPLE_TEST
  cout << "S20 D20 is ";
  if (!is_valid_checkout(60, "S20 D20"))
    cout << "not ";
  cout << "a valid checkout for target 60" << endl;
    
  cout << "T20 T20 T19 D16 is ";
  if (!is_valid_checkout(209, "T20 T20 T19 D16"))
    cout << "not ";
  cout << "a valid checkout for target 209" << endl;
#else
  {
    struct Q3Test {
      int target;
      const char *str;
      bool expected;
    };
    Q3Test tests[7] = {
      {32, "D16", true},
      {48, "D16 S16", false},
      {168, "T20 T19 DB", false},
      {167, "T20 T19 DB", true},
      {209, "T20 T20 D16 T19", false},
      {209, "T20 T20 T19 D16", true},
      {501, "T20 T20 T20 T20 T20 T20 DB T17 D20", true}
    };
    for (int n=0; n<7; n++) {
      cout << tests[n].str << " is ";
      bool result = is_valid_checkout(tests[n].target, tests[n].str);
      if (!result)
	cout << "not ";
      cout << "a valid checkout for target " << tests[n].target << " ";
      cout << ((result == tests[n].expected) ? "[expected]" : "unexpected")
	   << endl;
    }
  }
#endif
  cout << endl;

  cout << "====================== Question 4 ======================" << endl << endl;

  
#ifdef SIMPLE_TEST
  cout << "Checkout for 32 in 1 dart(s) or less:" << endl;
  cout << find_checkout(32, 1) << endl << endl; // possible
  cout << "Checkout for 166 in 3 dart(s) or less:" << endl;
  cout << find_checkout(166, 3) << endl << endl; // impossible
  cout << "Checkout for 209 in 4 dart(s) or less:" << endl;
  cout << find_checkout(209, 4) << endl << endl; // possible
#else
  struct Q4Test {
    int target;
    int darts;
    bool possible;
  };
  Q4Test tests[9] = {
    {19, 1, false},
    {19, 2, true},    
    {32, 1, true},
    {60, 2, true},
    {80, 3, true},    
    {168, 3, false},
    {167, 3, true},
    {209, 4, true},
    {501, 10, true}
  };
  for (int n=0; n<9; n++) {
    cout << "Checkout for " << tests[n].target << " in " << tests[n].darts
	 << " darts(s) or less:" << endl;
      auto raw = find_checkout(tests[n].target, tests[n].darts);
    string result = normalise(raw);
    cout << result << " ";

    int count = 0;
    if (result != "impossible") {
      count = count_darts(result);
      cout << "[" << count << " dart(s)] ";
    }
    
    if (!tests[n].possible) 
      cout << ((result == "impossible") ? "[expected]" : "[unexpected]")
	   << endl;
    else {
      int count = 0;
      bool valid = is_valid_checkout(tests[n].target, result.c_str());
      cout << ((valid && count <= tests[n].darts) ? "[expected]"
	       : "[unexpected]") << endl;
    }
    cout << endl;
  }
#endif
  cout << "======================= The End ========================" << endl << endl;
  
  return 0;
}