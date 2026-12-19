
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sstream>
#include <cctype>
#include "darts.h"

using namespace std;


// Counts the number of darts in a given string.
// Each whitespace-separated word represents one dart.
int count_darts(string area_sequence)
{
    stringstream ss(area_sequence);
    string l;
    int count = 0;

    while (ss >> l)
        count++;

    return count;
}


// Returns the score of a dartboard area.
// S = single, D = double, T = treble.
// SB = 25 points, DB = 50 points.
int score(const char* area)
{
    // Check whether the second character is a digit.
    // If it is, the area is S1-S20, D1-D20 or T1-T20.
    if (isdigit(*(area+1)))
    {
        int multiplicityFactor = 0;

        // Determine the scoring multiplier.
        switch (*area)
        {
            case 'S':
                multiplicityFactor = 1;
                break;

            case 'D':
                multiplicityFactor = 2;
                break;

            case 'T':
                multiplicityFactor = 3;
                break;
        }

        // If the area has two characters, it is between 1 and 9.
        if (strlen(area) == 2)
        {
            return multiplicityFactor * static_cast<int>(*(area+1) - '0');
        }
        // Otherwise, it is between 10 and 20.
        else
        {
            return multiplicityFactor *(static_cast<int>(*(area+1) - '0') * 10 + static_cast<int>(*(area+2) - '0'));
        }
    }
    else
    {
        // Handle the two bullseye areas.
        if (*area == 'S')
            return 25;
        else
            return 50;
    }
}


// Returns the last dart area in a sequence.
// The stringstream extracts each word.
// When the loop finishes, l contains the last word.
string last_in(string area_sequence)
{
    stringstream ss(area_sequence);
    string l;

    while (ss >> l);

    return l;
}


// Checks whether a sequence is a valid checkout.
// A valid checkout must:
// 1. Score exactly the target.
// 2. Finish with a double (D1-D20 or DB).
bool is_valid_checkout(int target, string area_sequence)
{
    stringstream ss(area_sequence);
    string area;
    int points = 0;

    // Calculate the total score of all darts.
    while (ss >> area)
    {
        points += score(area.c_str());
    }

    // After the loop, area contains the final dart.
    if (points == target && area[0] == 'D')
    {
        return true;
    }

    return false;
}


// Recursive helper function for finding a sequence of darts.
//
// target: points that still need to be scored.
// darts_left: number of darts available in this recursive search.
// sequence: stores the sequence found.
//
// Returns true if exactly target points can be scored
// using exactly darts_left darts.
bool find_sequence(int target, int darts_left, string& sequence)
{
    // BASE CASE:
    // If no darts remain, the target must also be zero.
    if (darts_left == 0)
        return target == 0;

    // PRUNING:
    // A dart cannot score more than 60 points (T20).
    // Therefore, these situations cannot produce a solution.
    if (target < 0 || target > 60 * darts_left)
        return false;

    // Try all 20 numbered segments.
    for (int i = 1; i <= 20; i++)
    {
        // For each number, create its treble, double and single areas.
        string areas[3] = {
            "T" + to_string(i),
            "D" + to_string(i),
            "S" + to_string(i)
        };

        // Try each of the three possible scoring areas.
        for (int j = 0; j < 3; j++)
        {
            // Calculate the score of the current area.
            int points = score(areas[j].c_str());

            // Only consider darts that do not exceed the remaining target.
            if (points <= target)
            {
                // Stores the sequence found by the recursive call.
                string rest;

                // Choose this dart, subtract its score,
                // and recursively search with one fewer dart.
                if (find_sequence(target - points,
                                  darts_left - 1, rest))
                {
                    // The current dart is the first dart in the sequence.
                    sequence = areas[j];

                    // Append the sequence returned by the recursive call.
                    if (!rest.empty())
                        sequence += " " + rest;

                    // A valid sequence has been found.
                    return true;
                }
            }
        }
    }

    // The numbered segments do not include the bullseyes.
    // Therefore, try SB (25 points) and DB (50 points) separately.
    string bulls[2] = {"SB", "DB"};

    for (int i = 0; i < 2; i++)
    {
        int points = score(bulls[i].c_str());

        if (points <= target)
        {
            string rest;

            // Recursively search after choosing the current bullseye.
            if (find_sequence(target - points,
                              darts_left - 1, rest))
            {
                // Construct the complete sequence.
                sequence = bulls[i];

                if (!rest.empty())
                    sequence += " " + rest;

                return true;
            }
        }
    }

    // All possible dart areas have been tried without success.
    return false;
}


// Finds a valid checkout using as few darts as possible.
// If multiple shortest checkouts exist, prefer D20 or D16 as the final dart.
string find_checkout(int target, int max_darts)
{
    // Invalid target or no available darts.
    if (target <= 0 || max_darts <= 0)
        return "impossible";

    // Store all possible final darts.
    // The final dart must always be a double.
    string final_darts[22];

    // Give priority to the two preferred finishing areas.
    final_darts[0] = "D20";
    final_darts[1] = "D16";

    int index = 2;

    // Add all remaining numbered doubles.
    // D20 and D16 are skipped because they are already included.
    for (int i = 1; i <= 20; i++)
    {
        if (i != 20 && i != 16)
            final_darts[index++] = "D" + to_string(i);
    }

    // Add the double bullseye as another possible final dart.
    final_darts[index++] = "DB";

    // Try increasing numbers of darts.
    // This guarantees that the first solution uses the fewest darts.
    for (int darts = 1; darts <= max_darts; darts++)
    {
        // Try each possible final double in priority order.
        for (int i = 0; i < index; i++)
        {
            // Calculate the score needed before the final dart.
            int remaining = target - score(final_darts[i].c_str());

            // Skip this final dart if it already exceeds the target.
            if (remaining < 0)
                continue;

            string sequence;

            // Recursively find the earlier darts.
            // One dart is reserved for the final double.
            if (find_sequence(remaining, darts - 1, sequence))
            {
                // Add a space between the earlier darts and final dart.
                if (!sequence.empty())
                    sequence += " ";

                // Append the final double.
                sequence += final_darts[i];

                // Return the first valid checkout found.
                return sequence;
            }
        }
    }

    // No valid checkout exists within max_darts.
    return "impossible";
}
