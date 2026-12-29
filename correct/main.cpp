#include <iostream>
#include <cstring>
#include "correct.h"

using namespace std;

int main()
{
    // --------------------------------------------------
    // TEST 1: Convert individual ASCII characters to binary.
    // --------------------------------------------------

    char binary[9];

    // Convert 'A' into its 8-bit ASCII binary representation.
    ascii_to_binary('A', binary);
    cout << "The ASCII code of 'A' is " << int('A')
         << " which in binary is " << binary << endl;

    // Convert 'r' into its 8-bit ASCII binary representation.
    ascii_to_binary('r', binary);
    cout << "The ASCII code of 'r' is " << int('r')
         << " which in binary is " << binary << endl;

    // Convert 't' into its 8-bit ASCII binary representation.
    ascii_to_binary('t', binary);
    cout << "The ASCII code of 't' is " << int('t')
         << " which in binary is " << binary << endl << endl;


    // --------------------------------------------------
    // TEST 2: Convert an 8-bit binary number into ASCII.
    // --------------------------------------------------

    char ch;

    // Convert the binary representation of ASCII 65 into 'A'.
    ch = binary_to_ascii("01000001");

    cout << "The character corresponding to the binary number "
         << "01000001 is '" << ch << "'" << endl << endl;


    // --------------------------------------------------
    // TEST 3: Convert a text string into a binary stream.
    // --------------------------------------------------

    char encoded[512], text[32];

    // Convert every character in "Art" into its 8-bit ASCII binary representation.
    // The resulting binary stream contains 24 bits (3 characters * 8 bits).
    text_to_binary("Art", encoded);

    cout << "'Art' encoded as binary is " << encoded << endl << endl;


    // --------------------------------------------------
    // TEST 4: Convert a binary stream back into text.
    // --------------------------------------------------

    // Convert the 24-bit binary stream into three ASCII characters.
    binary_to_text("010000010111001001110100", text);

    cout << "010000010111001001110100 decoded as text is '"
         << text << "'" << endl << endl;


    // --------------------------------------------------
    // TEST 5: Add error-correction bits to binary data.
    // --------------------------------------------------

    char correct[512];

    // Test error correction using the first group of four data bits.
    // Expected result: 1001100.
    add_error_correction("0100", correct);

    cout << "0100" << " with error correction bits inserted is: "
         << endl << correct << endl << endl;

    // Test error correction using another group of four data bits.
    // Expected result: 1101001.
    add_error_correction("0001", correct);

    cout << "0001" << " with error correction bits inserted is: "
         << endl << correct << endl << endl;

    // Test error correction on a complete binary representation of "Art".
    // Each group of four data bits is converted into seven encoded bits.
    add_error_correction("010000010111001001110100", correct);

    cout << "010000010111001001110100 with error correction bits inserted is: "
         << endl << correct << endl << endl;


    // --------------------------------------------------
    // TEST 6: Decode a code word without transmission errors.
    // --------------------------------------------------

    char decoded[512];
    int errors = 0;

    // Copy a valid 7-bit code word into correct.
    // strcpy() copies the string, including its terminating null character.
    strcpy(correct, "1001100");

    // Check the parity bits, extract the original four data bits
    // and return the number of errors corrected.
    errors = decode(correct, decoded);

    cout << correct << " decoded is " << decoded
         << " (" << errors << " errors corrected)" << endl << endl;


    // --------------------------------------------------
    // TEST 7: Decode a code word containing a single-bit error.
    // --------------------------------------------------

    // Copy a code word in which bit 6 has been corrupted.
    strcpy(correct, "1001110");

    // Detect the incorrect bit, flip it and extract the original data.
    errors = decode(correct, decoded);

    cout << correct << " decoded is " << decoded
         << " (" << errors << " errors corrected)" << endl << endl;


    // --------------------------------------------------
    // TEST 8: Decode a longer binary stream containing errors.
    // --------------------------------------------------

    // Copy a received stream containing multiple 7-bit code words.
    strcpy(correct, "100111011010010001110010101000011011001100");

    // Decode every 7-bit code word, correcting any detected single-bit errors.
    // The output contains four original data bits for every code word.
    errors = decode(correct, decoded);

    cout << correct << " decoded is:" << endl
         << decoded << " (" << errors << " errors corrected)" << endl;

    // Convert the recovered binary data stream into readable text.
    binary_to_text(decoded, text);

    cout << "which as text is '" << text << "'" << endl << endl;


    // --------------------------------------------------
    // TEST 9: Decode a larger binary stream containing errors.
    // --------------------------------------------------

    // Copy a longer received binary stream into correct.
    strcpy(correct, "00011000001001010001000001001100110011010011101101111110000101111001101100110010010101010100000000100110010000110101010011001101010100110011");

    // Correct transmission errors and recover the original data bits.
    errors = decode(correct, decoded);

    cout << correct << " decoded is:" << endl
         << decoded << " (" << errors << " errors corrected)" << endl;

    // Convert the recovered binary stream into its original text.
    binary_to_text(decoded, text);

    cout << "which as text is '" << text << "'" << endl << endl;

}