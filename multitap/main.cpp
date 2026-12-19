#include <iostream>
#include <fstream>

using namespace std;

#include "multitap.h"

int main() {

  int size;
  char multitap[512];

  multitap[0] = '\0';

  cout << "====================== Question 1 ======================" << endl << endl;

  size = encode_character('c', multitap);
  cout << "The character 'c' encoded in multitap is '" << multitap << "' (" << size << " keystrokes)" << endl;

  size = encode_character('5', multitap);
  cout << "The character '5' encoded in multitap is '" << multitap << "' (" << size << " keystrokes)" << endl;

  size = encode_character('Q', multitap);
  cout << "The character 'Q' encoded in multitap is '" << multitap << "' (" << size << " keystrokes)" << endl;

  size = encode_character(' ', multitap);
  cout << "The character ' ' encoded in multitap is '" << multitap << "' (" << size << " keystrokes)" << endl;

  size = encode_character(',', multitap);
  cout << "The character ',' encoded in multitap is '" << multitap << "' (" << size << " keystrokes)" << endl;
  
  cout << endl;
  multitap[0] = '\0';

  cout << "====================== Question 2 ======================" << endl << endl;

  encode("aA1a", multitap);
  cout << "The string 'aA1a' encoded in multitap is '" << multitap << "'" << endl;

  encode("HelloHELLO", multitap);
  cout << "The string 'HelloHELLO' encoded in multitap is '" << multitap << "'" << endl;

  encode("Meet Anna at 5pm", multitap);
  cout << "The string 'Meet Anna at 5pm' encoded in multitap is '" << multitap << "'" << endl;

  encode("aBcD", multitap);
  cout << "The string 'aBcD' encoded in multitap is '" << multitap << "'" << endl;

  encode("aaAA", multitap);
  cout << "The string 'aaAA' encoded in multitap is '" << multitap << "'" << endl;

  encode("a1b2c3", multitap);
  cout << "The string 'a1b2c3' encoded in multitap is '" << multitap << "'" << endl;

  encode("A a B b", multitap);
  cout << "The string 'A a B b' encoded in multitap is '" << multitap << "'" << endl;

  encode("...!!!???", multitap);
  cout << "The string '...!!!???' encoded in multitap is '" << multitap << "'" << endl;

  encode("...!!!???", multitap);
  cout << "The string '...!!!??" "?'" 
     << " encoded in multitap is '" << multitap << "'" << endl;
  
  encode("a22bb33ccc", multitap);
  cout << "The string 'a22bb33ccc' encoded in multitap is '" << multitap << "'" << endl;

  cout << "====================== Question 3 ======================" << endl << endl;

  ifstream input("message.txt");
  cout << "The plaintext for the multitap encoded message in 'message.txt' is: " << endl;
  decode(input, cout);
  input.close();

  cout << endl;

  return 0;
}