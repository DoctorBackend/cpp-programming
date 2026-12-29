#include <iostream>
#include <cctype>
#include <fstream>
#include "piglatin.h"

using namespace std;

int main()
{
    // --------------------------------------------------
    // TEST 1: Find the position of the first vowel.
    // --------------------------------------------------

    int vowel;

    // Find the first vowel in "Passionfruit".
    // Expected result: 1 ('a').
    vowel = findFirstVowel("Passionfruit");

    cout << "The first vowel in 'Passionfruit' occurs at position "
         << vowel << endl;

    // Find the first vowel in "prune".
    // Expected result: 2 ('u').
    vowel = findFirstVowel("prune");

    cout << "The first vowel in 'prune' occurs at position "
         << vowel << endl;

    // Test a word where 'y' is the first and only vowel-like character.
    // However, 'y' is not considered a vowel at the beginning or end.
    // Expected result: -1.
    vowel = findFirstVowel("my");

    cout << "The first vowel in 'my' occurs at position "
         << vowel << endl;

    // Test a word containing 'y' in the middle.
    // Expected result: 2 ('y').
    vowel = findFirstVowel("chrysanthemum");

    cout << "The first vowel in 'chrysanthemum' occurs at position "
         << vowel << endl;

    cout << endl;


    // --------------------------------------------------
    // TEST 2: Translate individual English words into Pig Latin.
    // --------------------------------------------------

    char translated[100];

    // Test a word beginning with consonants.
    // Move the consonants before the first vowel to the end and append "ay".
    // Expected result: apegray.
    translateWord("grape", translated);

    cout << "In Pig Latin 'grape' is '"
         << translated << "'." << endl;

    // Test a word beginning with a vowel.
    // Append "way" without moving any characters.
    // Expected result: orangeway.
    translateWord("orange", translated);

    cout << "In Pig Latin 'orange' is '"
         << translated << "'." << endl;

    // Test a word beginning with an uppercase consonant.
    // The translated word should preserve its initial uppercase letter.
    // Expected result: Ananabay.
    translateWord("Banana", translated);

    cout << "In Pig Latin 'Banana' is '"
         << translated << "'." << endl;

    // Test a word beginning with an uppercase 'Y'.
    // Since 'y' is the first character, it is not considered a vowel.
    // The first vowel is 'e'.
    // Expected result: EllowYay.
    translateWord("Yellow", translated);

    cout << "In Pig Latin 'Yellow' is '"
         << translated << "'." << endl;

    cout << endl;


    // --------------------------------------------------
    // TEST 3: Translate an entire input file into Pig Latin.
    // --------------------------------------------------

    cout << "The file 'fruit.txt' translated into Pig Latin is:"
         << endl << endl;

    ifstream input;

    // Open the input file containing the original English text.
    input.open("fruit.txt");

    // Translate the contents of the input stream into Pig Latin.
    // The translated text is written to cout (the console).
    translateStream(input, cout);

    // Close the input file after processing is complete.
    input.close();

    cout << endl;

    return 0;
}