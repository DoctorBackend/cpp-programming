#include "words.h"
#include <cctype>
#include <cstring>

// Reverses str1 and stores the result in reversed
void reverse(const char* str1, char* reversed)
{
    // Start from the last character and copy backwards
    for (int i = strlen(str1) - 1; i >= 0; i--)
    {
        *reversed = str1[i];
        reversed++;
    }

    // Add the null terminator to mark the end of the reversed string
    *reversed = '\0';
}

// Compares two strings, ignoring punctuation and letter case
int compare(const char* str1, const char* str2)
{
    // Skip non-alphabetic characters in the first string
    if (*str1 != '\0' && !isalpha((unsigned char)*str1))
    {
        return compare(str1 + 1, str2);
    }

    // Skip non-alphabetic characters in the second string
    if (*str2 != '\0' && !isalpha((unsigned char)*str2))
    {
        return compare(str1, str2 + 1);
    }

    // If the current characters are different, the strings do not match
    if (tolower((unsigned char)*str1) != tolower((unsigned char)*str2))
        return 0;

    // Both strings have reached their end, so they are equal
    if (*str1 == '\0')
    {
        return 1;
    }

    // Move to the next character in both strings
    return compare(str1 + 1, str2 + 1);
}

// Checks whether a sentence is a palindrome, ignoring punctuation and case
int palindrome(const char* sentence)
{
    int left = 0;
    int right = strlen(sentence) - 1;

    // Compare characters from both ends, moving towards the centre
    while (left < right)
    {
        // Skip non-alphabetic characters from the left
        if (!isalpha((unsigned char)sentence[left]))
        {
            left++;
        }
        // Skip non-alphabetic characters from the right
        else if (!isalpha((unsigned char)sentence[right]))
        {
            right--;  // Move left (corrected from right++)
        }
        // Compare characters without considering letter case
        else if (tolower((unsigned char)sentence[left++]) !=
                 tolower((unsigned char)sentence[right--]))
        {
            return 0;
        }
    }

    // All corresponding characters matched
    return 1;
}

// Checks whether two strings are anagrams, ignoring punctuation and case
int anagram(const char* str1, const char* str2)
{
    // Store the frequency of each letter (a-z)
    int letters[26] = {0};

    // Count each alphabetic character in the first string
    for (int i = 0; str1[i] != '\0'; i++)
        if (isalpha((unsigned char)str1[i]))
            letters[tolower((unsigned char)str1[i]) - 'a']++;

    // Subtract the frequency of each alphabetic character in the second string
    for (int i = 0; str2[i] != '\0'; i++)
        if (isalpha((unsigned char)str2[i]))
            letters[tolower((unsigned char)str2[i]) - 'a']--;

    // If any frequency is non-zero, the strings contain different letters
    for (int i = 0; i < 26; i++)
        if (letters[i] != 0)
            return 0;

    // All letter frequencies match, so the strings are anagrams
    return 1;
}