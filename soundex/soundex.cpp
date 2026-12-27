#include <cctype>
#include "soundex.h"

/* Returns the Soundex digit for a letter, or '0' if the letter is ignored */
char digit(char letter) {
  switch (tolower(letter)) {
    case 'b': case 'f': case 'p': case 'v':
      return '1';
    case 'c': case 'g': case 'j': case 'k':
    case 'q': case 's': case 'x': case 'z':
      return '2';
    case 'd': case 't':
      return '3';
    case 'l':
      return '4';
    case 'm': case 'n':
      return '5';
    case 'r':
      return '6';
    default:
      return '0';
  }
}

/* Encodes a surname into a four-character Soundex code */
void encode(const char* surname, char* soundex) {
  // Store the first letter of the surname in uppercase
  soundex[0] = toupper(surname[0]);

  // Store the Soundex digit of the first letter
  char previous = digit(surname[0]);

  // The first position is already occupied by the first letter
  int length = 1;

  // Process the remaining letters until the surname ends or four characters are reached
  for (int i = 1; surname[0] != '\0' && surname[i] != '\0' && length < 4; i++) {
    // Get the Soundex digit corresponding to the current letter
    char current = digit(surname[i]);

    // Ignore letters with no Soundex digit and consecutive identical digits
    if (current != '0' && current != previous) {
      soundex[length] = current;
      length++;
    }

    // Remember the current digit for comparison with the next letter
    previous = current;
  }

  // Fill any remaining positions with zeros
  while (length < 4) {
    soundex[length] = '0';
    length++;
  }

  // Terminate the Soundex string
  soundex[4] = '\0';
}

/* Recursively checks whether two Soundex codes are identical */
int compare(const char* one, const char* two) {
  // If the current characters differ, the strings are not identical
  if (*one != *two)
    return 0;

  // If both strings have reached the end, they are identical
  if (*one == '\0')
    return 1;

  // Compare the next characters recursively
  return compare(one + 1, two + 1);
}

/* Counts the words in a sentence that have the same Soundex code as the surname */
int count(const char* surname, const char* sentence) {
  // Encode the surname whose Soundex code will be used for comparison
  char target[5];
  encode(surname, target);

  // Temporary array for storing each word from the sentence
  char word[100];

  // Tracks the number of characters in the current word
  int length = 0;

  // Tracks the number of words with matching Soundex codes
  int matches = 0;

  // Read the sentence character by character
  for (int i = 0; ; i++) {
    // If the character is a letter, add it to the current word
    if (isalpha(sentence[i])) {
      if (length < 99) {
        word[length] = sentence[i];
        length++;
      }
    } 
    else if (length > 0) {
      // A word has just ended, so terminate it
      word[length] = '\0';

      // Encode the current word
      char code[5];
      encode(word, code);

      // Increase the match count if both Soundex codes are identical
      matches += compare(target, code);

      // Reset the length to start collecting the next word
      length = 0;
    }

    // Stop processing when the end of the sentence is reached
    if (sentence[i] == '\0')
      break;
  }

  // Return the total number of matching words
  return matches;
}