#include "braille.h"
#include <iostream>
#include <cctype>
#include <cstring>
#include <fstream>

using namespace std;

// Encodes a single character into its corresponding Braille representation.
// Returns the length of the resulting Braille string.
int encode_character(char ch, char braille[])
{
    // Initialise the output string as empty.
    braille[0] = '\0';

    // Check whether the character is an alphabetic letter.
    if (isalpha(ch))
    {
        // If the character is uppercase, add the capital sign first.
        if (isupper(ch))
        {
            strcpy(braille, ".....O");

            // Convert the character to lowercase to reuse the
            // existing lowercase Braille encodings.
            ch = tolower(ch);
        }

        // Encode the alphabetic character using its Braille pattern.
        switch (ch)
        {
            case 'a':
                strcat(braille, "O.....");
                break;

            case 'b':
                strcat(braille, "OO....");
                break;

            case 'c':
                strcat(braille, "O..O..");
                break;

            case 'd':
                strcat(braille, "O..OO.");
                break;

            case 'e':
                strcat(braille, "O...O.");
                break;

            case 'f':
                strcat(braille, "OO.O..");
                break;

            case 'g':
                strcat(braille, "OO.OO.");
                break;

            case 'h':
                strcat(braille, "OO..O.");
                break;

            case 'i':
                strcat(braille, ".O.O..");
                break;

            case 'j':
                strcat(braille, ".O.OO.");
                break;

            case 'k':
                strcat(braille, "O.O...");
                break;

            case 'l':
                strcat(braille, "OOO...");
                break;

            case 'm':
                strcat(braille, "O.OO..");
                break;

            case 'n':
                strcat(braille, "O.OOO.");
                break;

            case 'o':
                strcat(braille, "O.O.O.");
                break;

            case 'p':
                strcat(braille, "OOOO..");
                break;

            case 'q':
                strcat(braille, "OOOOO.");
                break;

            case 'r':
                strcat(braille, "OOO.O.");
                break;

            case 's':
                strcat(braille, ".OOO..");
                break;

            case 't':
                strcat(braille, ".OOOO.");
                break;

            case 'u':
                strcat(braille, "O.O..O");
                break;

            case 'v':
                strcat(braille, "OOO..O");
                break;

            case 'w':
                strcat(braille, ".O.OOO");
                break;

            case 'x':
                strcat(braille, "O.OO.O");
                break;

            case 'y':
                strcat(braille, "O.OOOO");
                break;

            case 'z':
                strcat(braille, "O.O.OO");
                break;
        }
    }

    // Check whether the character is a digit.
    else if (isdigit(ch))
    {
        // Add the Braille number sign before the digit.
        strcpy(braille, "..OOOO");

        // Encode the digit using the corresponding Braille letter pattern.
        // Digits 1-9 reuse letters a-i, and 0 reuses j.
        switch (ch)
        {
            case '1':
                strcat(braille, ".O.O..");
                break;

            case '0':
                strcat(braille, ".O.OO.");
                break;

            case '2':
                strcat(braille, "O.O...");
                break;

            case '3':
                strcat(braille, "OOO...");
                break;

            case '4':
                strcat(braille, "O.OO..");
                break;

            case '5':
                strcat(braille, "O.OOO.");
                break;

            case '6':
                strcat(braille, "O.O.O.");
                break;

            case '7':
                strcat(braille, "OOOO..");
                break;

            case '8':
                strcat(braille, "OOOOO.");
                break;

            case '9':
                strcat(braille, "OOO.O.");
                break;
        }
    }

    // Check whether the character is a punctuation mark.
    else if (ispunct(ch))
    {
        // Encode supported punctuation marks using their Braille patterns.
        switch (ch)
        {
            case '.':
                strcat(braille, ".O..OO");
                break;

            case ',':
                strcat(braille, ".O....");
                break;

            case ';':
                strcat(braille, ".OO...");
                break;

            case '-':
                strcat(braille, "..O..O");
                break;

            case '!':
                strcat(braille, ".OO.O.");
                break;

            case '?':
                strcat(braille, ".OO..O");
                break;

            // Both opening and closing brackets use the same encoding.
            case '(':
            case ')':
                strcat(braille, ".OO.OO");
                break;
        }
    }

    // If the character is not supported (for example, a space),
    // represent it using six unraised dots.
    else
    {
        strcat(braille, "......");
    }

    // Return the total number of characters in the Braille encoding.
    // Normally 6, or 12 when a capital or number sign is included.
    return strlen(braille);
}


// Recursively encodes an entire plaintext string into Braille.
// Each character is converted separately using encode_character().
void encode(const char* plaintext, char* braille)
{
    // BASE CASE: Stop when the end of the plaintext string is reached.
    if (*plaintext == '\0')
    {
        return;
    }

    // Store the current character and move the plaintext pointer forward.
    char ch = *plaintext++;

    // Encode the current character and obtain the number of
    // characters written into the Braille output string.
    int size = encode_character(ch, braille);

    // RECURSIVE CASE:
    // Process the next plaintext character.
    // Advance the output pointer by the number of characters written
    // so that the next encoding does not overwrite the previous one.
    encode(plaintext, (braille + size));
}


// Prints the Braille representation of a plaintext string
// as three rows of dots, followed by the original characters.
void print_braille(const char* plaintext, ostream& output)
{
    char braille[100];

    // Initialise the Braille output string.
    braille[0] = '\0';

    // Encode the entire plaintext string into a continuous Braille stream.
    encode(plaintext, braille);

    // Each Braille cell contains exactly six characters.
    // Calculate the number of cells in the encoded string.
    int cell = strlen(braille) / 6;

    // Print the Braille cells as three horizontal rows.
    for (int i = 0; i < 3; i++)
    {
        // Process each Braille cell from left to right.
        for (int a = 0; a < cell; a++)
        {
            // Each row contains two dot positions per Braille cell.
            for (int k = 0; k < 2; k++)
            {
                // Select the corresponding dot from the current cell.
                // i * 2 selects the correct row within the six positions.
                output << braille[a * 6 + i * 2 + k];
            }

            // Separate adjacent Braille cells with a space.
            output << " ";
        }

        // Move to the next row of Braille dots.
        output << endl;
    }

    // Print the original plaintext characters underneath the Braille cells.
    for (int i = 0; plaintext[i] != '\0'; i++)
    {
        // Capital letters and digits have an additional indicator cell.
        // Add extra spacing to account for these additional cells.
        if (isupper(plaintext[i]) || isdigit(plaintext[i]))
        {
            output << "   ";
        }

        // Print the original character underneath its Braille representation.
        output << plaintext[i] << "  ";
    }

    // Move to the next output line after printing all characters.
    output << endl;
}