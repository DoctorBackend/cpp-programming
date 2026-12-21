
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cassert>
#include <cctype>
#include <fstream>

using namespace std;

#include "dictionary.h"
#include "doublets.h"


// Checks whether a word exists in the dictionary.
// The static object is created only once and reused.
bool dictionary_search(const char *word) {
    static Dictionary dictionary("words.txt");
    return dictionary.search(word);
}


// Checks whether two words form a valid step in a word chain.
// Both words must have the same length, exist in the dictionary,
// and differ by exactly one character.
bool valid_step(const char* current_word, const char* next_word)
{
    // Reject words with different lengths or words not in the dictionary.
    if((strlen(current_word) != strlen(next_word)) ||
       (!dictionary_search(current_word) || !dictionary_search(next_word)))
    {
        return false;
    }

    int number_of_different_letters = 0;

    // Compare the characters at corresponding positions.
    while(*current_word != '\0' && *next_word != '\0')
    {
        if(*current_word != *next_word)
        {
            number_of_different_letters++;
        }

        current_word++;
        next_word++;
    }

    // A valid step must have exactly one different character.
    if(number_of_different_letters == 1)
    {
        return true;
    }

    return false;
}


// Displays a NULL-terminated word chain.
// The first and last words are uppercase, while intermediate
// words are converted to lowercase.
bool display_chain(const char* chain[], std::ostream& out)
{
    int count = 0;

    // Continue until the NULL terminator is reached.
    while(chain[count] != NULL)
    {
        // Check whether the output stream has already failed.
        if(out.fail())
        {
            return false;
        }

        // Keep the first and last words uppercase.
        if(count == 0 || chain[count + 1] == NULL)
        {
            out << chain[count];
        }
        else
        {
            // Make a copy so that the original word is not modified.
            char buffer[20];
            strcpy(buffer, chain[count]);

            // Convert every character in the intermediate word to lowercase.
            for(int i = 0; buffer[i] != '\0'; i++)
            {
                buffer[i] = tolower(buffer[i]);
            }

            out << buffer;
        }

        // Print each word on a separate line.
        out << endl;

        // Check whether writing to the stream was successful.
        if(out.fail())
        {
            return false;
        }

        count++;
    }

    return true;
}


// Checks whether a word appears more than once in a NULL-terminated chain.
// This is useful for detecting duplicate words in a completed chain.
bool already_exists_in_chain(const char* word, const char* chain[])
{
    int index = 0;
    int count = 0;

    // Examine every word in the chain.
    while(chain[index] != NULL)
    {
        if(!strcmp(word, chain[index]))
        {
            count++;
        }

        index++;
    }

    // More than one occurrence means the word is duplicated.
    if(count > 1)
    {
        return true;
    }

    return false;
}


// Checks whether a complete word chain is valid.
// A valid chain must be non-empty, contain dictionary words,
// have valid steps between consecutive words, and contain no duplicates.
bool valid_chain(const char* chain[])
{
    int index = 0;

    // An empty chain is invalid.
    if(chain[index] == NULL)
    {
        return false;
    }

    // Examine every word until the NULL terminator.
    while(chain[index] != NULL)
    {
        // Reject a chain containing duplicate words.
        if(already_exists_in_chain(chain[index], chain))
        {
            return false;
        }

        // The first word only needs to exist in the dictionary.
        if(index == 0)
        {
            if(!dictionary_search(chain[0]))
            {
                return false;
            }
        }
        else
        {
            // Every subsequent word must form a valid step
            // with the word immediately before it.
            if(!valid_step(chain[index - 1], chain[index]))
            {
                return false;
            }
        }

        index++;
    }

    return true;
}


// Recursively searches for a chain connecting start_word to target_word.
// max_steps specifies the maximum number of transformations allowed.
bool find_chain(const char* start_word,
                const char* target_word,
                const char** answer_chain,
                int max_steps)
{
    // Open the dictionary file to search for possible next words.
    ifstream file("words.txt");
    char candidate[100];

    // Dynamically allocate memory for the current starting word.
    // This ensures that the word remains available after the function returns.
    char* new_start = new char[strlen(start_word) + 1];
    strcpy(new_start, start_word);

    // Store the starting word in the current position of the answer chain.
    // The next position is initially marked as the end of the chain.
    *answer_chain = new_start;
    *(answer_chain + 1) = NULL;

    // If the current word is already the target, the chain is complete.
    if(strcmp(start_word, target_word) == 0)
    {
        return true;
    }

    // If no transformations are left, the search cannot continue.
    if(max_steps <= 0)
    {
        delete[] new_start;
        *answer_chain = NULL;
        return false;
    }

    // Read every word from the dictionary as a possible next candidate.
    while(file >> candidate)
    {
        // A candidate must have the same length as the current word.
        if(strlen(candidate) != strlen(start_word))
        {
            continue;
        }

        // Check whether the candidate forms a valid step.
        // Also check whether it has already appeared in the chain.
        if(valid_step(start_word, candidate) &&
           !already_exists_in_chain(candidate, answer_chain))
        {
            // Recursively search from the candidate.
            // Move to the next position in the answer chain
            // and reduce the remaining number of allowed steps.
            if(find_chain(candidate, target_word,
                          answer_chain + 1, max_steps - 1))
            {
                // A successful recursive call means a complete chain was found.
                // Keep the allocated memory because the answer chain needs it.
                return true;
            }
        }
    }

    // No valid chain was found from this starting word.
    // Release the memory allocated by this function call.
    delete[] new_start;
    *answer_chain = NULL;

    return false;
}
