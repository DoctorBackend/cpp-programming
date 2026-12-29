#include "piglatin.h"
#include <cctype>
#include <cstring>
#include <fstream>

// Finds and returns the position of the first vowel in a word.
// Returns -1 if the word does not contain any vowels.
int findFirstVowel(const char* word)
{
    int index = 0;

    // Traverse the word character by character until the end is reached.
    while (*word != '\0')
    {
        // Check whether the current character is a standard vowel.
        if (*word == 'u' || *word == 'a' || *word == 'e' ||
            *word == 'i' || *word == 'o')
        {
            return index;
        }

        // 'y' is considered a vowel only if it is neither
        // the first nor the last character of the word.
        else if (*word == 'y')
        {
            if (index != 0 && *(word + 1) != '\0')
            {
                return index;
            }
        }

        // Move to the next character and update its position.
        word++;
        index++;
    }

    // No vowel was found in the word.
    return -1;
}


// Translates an English word into Pig Latin.
// Stores the resulting translation in the output parameter piglatin.
void translateWord(const char* english, char* piglatin)
{
    // Initialise the output string as an empty string.
    piglatin[0] = '\0';

    // RULE 5: If the word starts with a digit, leave it unchanged.
    if (isdigit(*english))
    {
        strcpy(piglatin, english);
    }

    // RULE 1: If the word starts with a vowel, append "way".
    // tolower() allows the vowel check to work with uppercase letters too.
    else if (tolower(*english) == 'u' || tolower(*english) == 'a' ||
             tolower(*english) == 'e' || tolower(*english) == 'i' ||
             tolower(*english) == 'o')
    {
        strcat(piglatin, english);
        strcat(piglatin, "way");
    }

    // Process words beginning with an alphabetic consonant.
    else if (isalpha(*english))
    {
        // Remember whether the original word starts with an uppercase letter.
        bool isUpper = isupper(*english);

        // Find the position of the first vowel.
        int index = findFirstVowel(english);

        // RULE 3: If no vowel exists, simply append "ay".
        if (index == -1)
        {
            strcat(piglatin, english);
            strcat(piglatin, "ay");
        }

        else
        {
            // RULE 2: Move all consonants before the first vowel
            // to the end of the word.
            //
            // First, copy the substring starting from the first vowel.
            int i = index;
            const char* remain = english;
            char* p = piglatin;

            for (; i < static_cast<int>(strlen(remain)); i++)
            {
                // Preserve the initial uppercase letter in the translated word.
                // All other characters are copied unchanged.
                *p = (isUpper && i == index)
                     ? toupper(*(remain + i))
                     : *(remain + i);

                p++;
            }

            // Copy the consonants from the beginning of the original word
            // to the end of the translated word.
            for (int i = 0; i < index; i++)
            {
                // If the original word started with an uppercase letter,
                // make the moved initial consonant lowercase.
                *p = (isUpper && i == 0)
                     ? tolower(*(english + i))
                     : *(english + i);

                p++;
            }

            // Terminate the translated word before appending the suffix.
            *p = '\0';

            // Append "ay" to complete the Pig Latin translation.
            strcat(piglatin, "ay");
        }
    }
}


// Reads words and characters from an input stream,
// translates each word into Pig Latin and writes the result
// to an output stream.
//
// Uses recursion to process the input stream until its end.
void translateStream(std::istream& in, std::ostream& out)
{
    // BASE CASE: Stop processing when the end of the input stream is reached.
    if (in.eof())
    {
        return;
    }

    // If the next character is not a letter or digit,
    // it is a separator such as a space, comma or newline.
    if (!isalnum(in.peek()))
    {
        char ch;

        // Read the separator character.
        in.get(ch);

        // Write the original separator unchanged to the output stream.
        out << ch;

        // RECURSIVE CASE: Continue processing the remaining input.
        translateStream(in, out);
    }

    else
    {
        char english[65];
        int index = 0;

        // Read the next complete word.
        // Continue while the next character is a letter or digit.
        while (isalnum(in.peek()))
        {
            char c;

            // Read one character from the input stream.
            in.get(c);

            // Store the character in the temporary word array.
            english[index] = c;
            index++;
        }

        // Terminate the extracted English word.
        english[index] = '\0';

        char piglatin[100];

        // Translate the extracted English word into Pig Latin.
        translateWord(english, piglatin);

        // Write the translated word to the output stream.
        out << piglatin;

        // RECURSIVE CASE: Process the remaining input stream.
        translateStream(in, out);
    }
}