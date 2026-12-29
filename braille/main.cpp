#include <iostream>
#include <fstream>

using namespace std;

#include "braille.h"

int main()
{
    // --------------------------------------------------
    // TEST 1: Encode individual characters into Braille.
    // --------------------------------------------------

    int size;
    char braille[512];

    // Initialise the output string as empty.
    braille[0] = '\0';

    // Encode a lowercase letter.
    // Expected result: .OOOO.
    // One Braille cell = 6 characters.
    size = encode_character('t', braille);

    cout << "The character 't' encoded in braille is '"
         << braille << "' (" << size << " characters)" << endl;

    // Encode an uppercase letter.
    // A capital sign is added before the lowercase letter encoding.
    // Expected result: .....OO.O.OO.
    // Two Braille cells = 12 characters.
    size = encode_character('Z', braille);

    cout << "The character 'Z' encoded in braille is '"
         << braille << "' (" << size << " characters)" << endl;

    // Encode a digit.
    // A number sign is added before the corresponding letter encoding.
    // Expected result: ..OOOOO.OOO.
    // Two Braille cells = 12 characters.
    size = encode_character('5', braille);

    cout << "The character '5' encoded in braille is '"
         << braille << "' (" << size << " characters)" << endl;

    // Encode a punctuation mark.
    // A period is represented by one Braille cell.
    size = encode_character('.', braille);

    cout << "The character '.' encoded in braille is '"
         << braille << "' (" << size << " characters)" << endl;

    cout << endl;


    // --------------------------------------------------
    // TEST 2: Recursively encode complete strings into Braille.
    // --------------------------------------------------

    // Initialise the output string before encoding.
    braille[0] = '\0';

    // Encode a string containing an uppercase letter and punctuation.
    // Each character is encoded recursively.
    encode("Hello!", braille);

    cout << "The string 'Hello!' encoded in braille is:"
         << endl << braille << endl << endl;

    // Test a more complex string containing:
    // - An uppercase letter.
    // - Lowercase letters.
    // - A hyphen.
    // - A digit.
    // - A question mark.
    encode("S-Club7?", braille);

    cout << "The string 'S-Club7?' encoded in braille is:"
         << endl << braille << endl;

    cout << endl;


    // --------------------------------------------------
    // TEST 3: Display the Braille representation visually.
    // --------------------------------------------------

    // Print three rows of Braille cells followed by the original text.
    // The output is directed to the console using cout.
    print_braille("Hello!", cout);

    cout << endl;

    // Test visual printing with uppercase letters, punctuation and digits.
    print_braille("S-Club7?", cout);

    cout << endl;

    return 0;
}