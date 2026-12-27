#include <iostream>
#include "words.h"

using namespace std;

int main() {

  // Array to store the reversed strings (including the null terminator)
  char reversed[9];

  // Reverse the first string and print the result
  reverse("lairepmi", reversed);
  cout << "'lairepmi' reversed is '" << reversed << "'" << endl;

  // Reverse the second string and print the result
  reverse("desserts", reversed);
  cout << "'desserts' reversed is '" << reversed << "'" << endl << endl;


  // Compare two strings, ignoring punctuation and letter case
  cout << "The strings 'this, and THAT......' and 'THIS and THAT!!!' are ";
  if (!compare("this, and THAT......", "THIS and THAT!!!"))
    cout << "NOT ";  // Print NOT if the strings are different
  cout << "the same" << endl << "  (ignoring punctuation and case)" << endl;

  // Compare strings that contain different words
  cout << "The strings 'this, and THAT' and 'THIS, but not that' are ";
  if (!compare("this, and THAT", "THIS, but not that"))
    cout << "NOT ";
  cout << "the same" << endl << "  (ignoring punctuation and case)" << endl << endl;


  // Check whether "rotor" reads the same forwards and backwards
  cout << "The string 'rotor' is ";
  if (!palindrome("rotor"))
    cout << "NOT ";
  cout << "a palindrome." << endl;

  // Check a palindrome containing spaces, punctuation and mixed case
  cout << "The string 'Madam I'm adam' is ";
  if (!palindrome("Madam I'm adam"))
    cout << "NOT ";
  cout << "a palindrome." << endl;

  // Check a string that is not a palindrome
  cout << "The string 'Madam I'm not adam' is ";
  if (!palindrome("Madam I'm not adam"))
    cout << "NOT ";
  cout << "a palindrome." << endl << endl;


  // Check whether the two strings contain the same letters (anagrams)
  // Spaces, punctuation and letter case should be ignored
  cout << "The string 'I am a weakish speller!' is ";
  if (!anagram("I am a weakish speller!", "William Shakespeare"))
    cout << "NOT ";
  cout << "an anagram of 'William Shakespeare'" << endl;

  // Check a string that should not be an anagram
  cout << "The string 'I am a good speller!' is ";
  if (!anagram("I am a good speller!", "William Shakespeare"))
    cout << "NOT ";
  cout << "an anagram of 'William Shakespeare'" << endl;

  return 0;  // Indicate successful program execution
}