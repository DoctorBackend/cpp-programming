```cpp
#include <iostream>
#include <cstring>
#include <cassert>
#include <cctype>
#include <fstream>
#include "scrabble.h"

using namespace std;



// Calculate the score of a single tile.
int tile_score(char tile)
{
    // Blank tiles have zero points.
    if (tile == ' ' || tile == '?')
    {
        return 0;
    }

    // toupper() allows us to handle both lowercase and uppercase letters.
    switch (toupper(tile))
    {
        case 'A':
        case 'E':
        case 'I':
        case 'L':
        case 'N':
        case 'O':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
            return 1;

        case 'D':
        case 'G':
            return 2;

        case 'B':
        case 'C':
        case 'M':
        case 'P':
            return 3;

        case 'F':
        case 'H':
        case 'V':
        case 'W':
        case 'Y':
            return 4;

        case 'K':
            return 5;

        case 'J':
        case 'X':
            return 8;

        case 'Q':
        case 'Z':
            return 10;

        // Return -1 if the character is not a valid letter.
        default:
            return -1;
    }
}


// Check whether a particular letter is still available in the tiles.
// If it is available, append it to played_tiles.

bool exists(char tile, const char* tiles, char* played_tiles)
{
    int count = 0;
    int blank_counter = 0;

    // Pointer to the beginning of the played_tiles string.
    char* played = played_tiles;

    // Count how many copies of the required letter exist in the original tiles.
    while (*tiles != '\0')
    {
        if (toupper(tile) == toupper(*tiles))
            count++;

        // Count available blank tiles.
        if (*tiles == ' ' || *tiles == '?')
            blank_counter++;

        // Move to the next character.
        tiles++;
    }

    // Subtract the letters and blanks that have already been used.
    while (*played != '\0')
    {
        if (toupper(tile) == toupper(*played))
            count--;

        if (*played == ' ' || *played == '?')
            blank_counter--;

        // Move to the next character in played_tiles.
        played++;
    }

    // Check whether we have either the required letter or a blank.
    if (count > 0 || blank_counter > 0)
    {
        // Prefer the real letter if one is available.
        if (count > 0)
            *played = tile;

        // Otherwise, use a blank tile.
        else
            *played = '?';

        // Add the null terminator to finish the string.
        *(played + 1) = '\0';

        return true;
    }

    return false;
}


// Check recursively whether a word can be formed from the tiles.

bool can_form_word_from_tiles(const char* word,
                              const char* tiles,
                              char* played_tiles,
                              bool first_call)
{
    // Initialise the output string only at the beginning of the function.
    // Recursive calls must preserve the letters already selected.
    if (first_call)
        played_tiles[0] = '\0';

    // Base case: we have successfully processed every letter in the word.
    if (*word == '\0')
        return true;

    // Remember the current length so that we can undo the last choice
    // if the recursive call fails.
    int previous_length = strlen(played_tiles);

    // Try to find a tile corresponding to the current letter.
    if (exists(*word, tiles, played_tiles))
    {
        // Move to the next letter of the word.
        // word + 1 points to the next character.
        if (can_form_word_from_tiles(word + 1, tiles, played_tiles, false))
            return true;

        // Backtracking:
        // If the remaining letters cannot be formed, remove the last tile
        // that was appended and restore the previous string.
        played_tiles[previous_length] = '\0';
    }

    return false;
}


// Calculate the total score of the played tiles.

int compute_score(const char played_tiles[],
                  ScoreModifier score_modifiers[])
{
    int total = 0;

    // Word multipliers are applied after calculating the letter scores.
    int word_modifier = 1;

    // Process each character in played_tiles.
    for (int i = 0; i < int(strlen(played_tiles)); i++)
    {
        switch (score_modifiers[i])
        {
            // Normal letter: add its original value.
            case ScoreModifier::NONE:
                total += tile_score(played_tiles[i]);
                break;

            // Double the value of this letter.
            case ScoreModifier::DOUBLE_LETTER_SCORE:
                total += 2 * tile_score(played_tiles[i]);
                break;

            // Triple the value of this letter.
            case ScoreModifier::TRIPLE_LETTER_SCORE:
                total += 3 * tile_score(played_tiles[i]);
                break;

            // Multiply the final word score by 2.
            case ScoreModifier::DOUBLE_WORD_SCORE:
                word_modifier *= 2;
                break;

            // Multiply the final word score by 3.
            case ScoreModifier::TRIPLE_WORD_SCORE:
                word_modifier *= 3;
                break;
        }
    }

    // Apply the accumulated word multiplier.
    total *= word_modifier;

    // Bonus of 50 points when all seven tiles are used.
    if (strlen(played_tiles) == 7)
    {
        total += 50;
    }

    return total;
}


// Find the highest-scoring dictionary word that can be
// formed using the available tiles.

int highest_scoring_word_from_tiles(const char* tiles,
                                    ScoreModifier score_modifiers[],
                                    char* word)
{
    // Open the dictionary file.
    ifstream in("words.txt");

    char current_word[512];
    char played_tiles[512];

    // -1 means that no valid dictionary word has been found yet.
    int highest_score = -1;

    // Initialise the output string.
    word[0] = '\0';

    // Read dictionary words one by one.
    while (in >> current_word)
    {
        // Check whether the current dictionary word can be formed.
        if (can_form_word_from_tiles(current_word, tiles, played_tiles, true))
        {
            // Calculate the score of the tiles used to form this word.
            int score = compute_score(played_tiles, score_modifiers);

            // If this word scores more than the previous best, update it.
            if (highest_score < score)
            {
                highest_score = score;

                // Store the new highest-scoring word in the output parameter.
                strcpy(word, current_word);
            }
        }
    }

    // Return -1 if no word was found, otherwise return the highest score.
    return highest_score;
}
