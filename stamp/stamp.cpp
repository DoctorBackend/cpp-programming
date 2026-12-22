
#include <iostream>
#include <openssl/sha.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <cassert>
#include <fstream>
#include "stamp.h"

using namespace std;


// Converts the raw binary SHA1 hash into
// a hexadecimal string (40 characters for SHA1).
void convert_hash(const unsigned char *str, char *output, int hash_length) 
{
    char append[16];
    strcpy(output, "");

    for (int n = 0; n < hash_length; n++) {
        sprintf(append, "%02x", str[n]);
        strcat(output, append);
    }
}


// Generates the SHA1 digest of the given text and stores
// its hexadecimal representation in digest.
void text_to_SHA1_digest(const char *text, char *digest) 
{
    unsigned char hash[SHA_DIGEST_LENGTH];

    SHA1((const unsigned char *) text, strlen(text), hash);

    convert_hash(hash, digest, SHA_DIGEST_LENGTH);
}


// Returns the number of consecutive leading zeros in a hexadecimal digest.
// Returns -1 if the digest contains an invalid hexadecimal character.
int leading_zeros(const char digest[])
{
    int count = 0;

    for (int i = 0; i < strlen(digest); i++)
    {
        // Check that every character is a valid lowercase hexadecimal digit.
        if (((digest[i] < 'a' || digest[i] > 'f') &&
             !(digest[i] <= '9' && digest[i] >= '0')) ||
            ((digest[i] > '9' || digest[i] < '0') &&
             !(digest[i] >= 'a' && digest[i] <= 'f')))
        {
            return -1;
        }

        // Count zeros only while they appear consecutively from the beginning.
        if (i == count && digest[i] == '0')
        {
            count++;
        }
    }

    return count;
}


// Reads the entire file and generates its SHA1 digest.
// Returns false if the file cannot be opened.
bool file_to_SHA1_digest(const char* filename, char* digest)
{
    ifstream in(filename);

    if (!in)
    {
        strcpy(digest, "error");
        return false;
    }

    string text;
    char c;

    // Read every character, including spaces and newlines.
    while (in.get(c))
        text += c;

    text_to_SHA1_digest(text.c_str(), digest);

    return true;
}


// Generates a valid email header by finding a counter
// that makes the SHA1 digest of the complete header
// contain at least five leading zeros.
bool make_header(const char* recipient, const char* filename, char* header)
{
    char body_digest[41];

    // Generate the digest of the message body.
    // Stop if the file cannot be read.
    if (!file_to_SHA1_digest(filename, body_digest))
        return false;

    // Construct the initial header:
    // recipient:body_digest:
    strcpy(header, recipient);
    strcat(header, ":");
    strcat(header, body_digest);
    strcat(header, ":");

    int base = strlen(header);  // Position where the counter will be appended.
    char digest[41];

    // Try counters starting from zero until a valid header is found.
    for (int count = 0; count < 10000000; count++)
    {
        // Append the current counter to the header.
        // Overwrites the previous counter on the next iteration.
        strcpy(header + base, to_string(count).c_str());

        // Calculate the SHA1 digest of the complete header.
        text_to_SHA1_digest(header, digest);

        // A valid header must have at least five leading zeros.
        if (leading_zeros(digest) >= 5)
            return true;
    }

    // No suitable counter was found within the allowed attempts.
    return false;
}


// Checks whether a received email header is valid.
MessageStatus check_header(const char* email_addres , const char* header , const char* filename)
{
    int colon = 0;

    // Count the colons to check the basic header format.
    // A valid header must contain exactly two colons.
    for (int i = 0; header[i] != '\0'; i++)
    {
        if (header[i] == ':')
        {
            colon++;
        }
    }

    if (colon != 2)
    {
        return INVALID_HEADER;
    }

    // strtok modifies the string, so make a copy of the original header.
    char copy[512];
    strcpy(copy, header);

    // Split the header into its three fields:
    // email address, body digest and counter.
    char* email = strtok(copy, ":");
    char* body_digset = strtok(nullptr, ":");
    char* counter = strtok(nullptr, ":");

    // Check that all three fields exist.
    if (!email || !body_digset || !counter)
    {
        return INVALID_HEADER;
    }

    // Verify that the header is addressed to the expected recipient.
    if (strcmp(email, email_addres) != 0)
    {
        return WRONG_RECIPIENT;
    }

    // Calculate the digest of the received message body
    // and compare it with the digest stored in the header.
    char digset[41];

    if (!file_to_SHA1_digest(filename, digset) ||
        strcmp(body_digset, digset) != 0)
    {
        return INVALID_MESSAGE_DIGEST;
    }

    // Calculate the SHA1 digest of the actual received header.
    char header_digset[41];
    text_to_SHA1_digest(header, header_digset);

    // Verify that the received header digest has at least
    // five leading zeros.
    if (leading_zeros(header_digset) < 5)
    {
        return INVALID_HEADER_DIGEST;
    }

    // All validation checks have passed.
    return VALID_EMAIL;
}
