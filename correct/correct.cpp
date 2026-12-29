#include <iostream>
#include <cstring>
#include <cmath>

using namespace std;

// Converts a character into its 8-bit ASCII binary representation.
void ascii_to_binary(char ch, char *binary)
{
    // Start with the most significant bit (128) and move towards the least significant bit.
    for (int n = 128; n; n >>= 1)
        *binary++ = (ch & n) ? '1' : '0';

    // Terminate the resulting binary string.
    *binary = '\0';
}

// Converts an 8-bit binary string into its corresponding ASCII character.
char binary_to_ascii(char *binary)
{
    int ch = 0;

    // Check each bit, starting with the most significant bit (128).
    for (int n = 0, slide = 128; n < 8; n++, slide >>= 1)
    {
        // If the current bit is 1, set the corresponding bit in ch.
        if (binary[n] == '1')
        {
            ch = ch | slide;
        }
    }

    return ch;
}

// Converts a text string into a continuous stream of binary digits.
// Uses recursion to process one character at a time.
void text_to_binary(const char* str, char* binary)
{
    // BASE CASE: Stop when the end of the input string is reached.
    if (*str != '\0')
    {
        // Convert the current character into its 8-bit binary representation.
        ascii_to_binary(*str, binary);

        // RECURSIVE CASE: Process the next character.
        // Move 1 character forward in str and 8 positions forward in binary.
        text_to_binary(str + 1, binary + 8);
    }
}

// Converts a binary stream into its corresponding text string.
void binary_to_text(const char* binary, char text[])
{
    char arr[9];
    int count = 0;

    // Process the binary stream in groups of 8 bits.
    while (*binary != '\0')
    {
        // Extract the next 8 bits into a temporary array.
        for (int i = 0; i < 8 && *binary != '\0'; i++)
        {
            arr[i] = *binary;

            // Terminate the temporary binary string after 8 bits.
            if (i == 7)
            {
                arr[i + 1] = '\0';
            }

            binary++;
        }

        // Convert the extracted 8-bit binary number into an ASCII character.
        text[count] = binary_to_ascii(arr);

        // Move to the next position in the output text.
        count++;
    }

    // Terminate the resulting text string.
    text[count] = '\0';
}

// Calculates the parity of three bits.
// Returns '0' if the number of 1s is even, otherwise returns '1'.
char parity(char d1, char d2, char d3)
{
    return ((d1 - '0') + (d2 - '0') + (d3 - '0')) % 2 == 0 ? '0' : '1';
}

// Calculates the parity of four bits.
// Returns '0' if the number of 1s is even, otherwise returns '1'.
char parity(char d1, char d2, char d3, char d4)
{
    return ((d1 - '0') + (d2 - '0') + (d3 - '0') + (d4 - '0')) % 2 == 0 ? '0' : '1';
}

// Adds three error-correction bits to every group of four data bits.
// Produces a 7-bit code word for each group.
void add_error_correction(const char data[], char correct[])
{
    int length = strlen(data);
    int count = 0;

    // Process the input data in groups of four bits.
    for (int i = 0; i < length / 4; i++)
    {
        // Calculate the three check bits using the specified parity equations.
        char c1 = parity(data[i * 4], data[i * 4 + 1], data[i * 4 + 3]);
        char c2 = parity(data[i * 4], data[i * 4 + 2], data[i * 4 + 3]);
        char c3 = parity(data[i * 4 + 1], data[i * 4 + 2], data[i * 4 + 3]);

        // Construct the 7-bit code word using the required interleaving order:
        // c1, c2, d1, c3, d2, d3, d4.
        for (int j = 0; j < 7; j++)
        {
            switch (j)
            {
                case 0:
                    correct[i * 7 + j] = c1;
                    break;

                case 1:
                    correct[i * 7 + j] = c2;
                    break;

                case 2:
                    correct[i * 7 + j] = data[i * 4];
                    break;

                case 3:
                    correct[i * 7 + j] = c3;
                    break;

                case 4:
                    correct[i * 7 + j] = data[i * 4 + 1];
                    break;

                case 5:
                    correct[i * 7 + j] = data[i * 4 + 2];
                    break;

                case 6:
                    correct[i * 7 + j] = data[i * 4 + 3];
                    break;
            }

            // Advance the output position.
            count++;
        }
    }

    // Terminate the resulting error-corrected binary string.
    correct[count] = '\0';
}

// Converts a 3-bit binary string into its decimal equivalent.
int binary_to_digit(char arr[])
{
    int sum = 0;

    // Calculate the decimal value using powers of two.
    for (int i = 2; i >= 0; i--)
    {
        sum += ((arr[i] - '0') * pow(2, 2 - i));
    }

    return sum;
}

// Detects and corrects single-bit errors in received 7-bit code words.
// Extracts the original four data bits from each corrected code word.
// Returns the total number of errors corrected.
int decode(char received[], char decoded[])
{
    int count = 0;
    int in = 0;

    // Process the received stream in groups of seven bits.
    for (int i = 0; i < strlen(received) / 7; i++)
    {
        // Calculate the three parity-check values (syndrome bits).
        char p1 = parity(received[i * 7 + 3], received[i * 7 + 4],
                         received[i * 7 + 5], received[i * 7 + 6]);

        char p2 = parity(received[i * 7 + 1], received[i * 7 + 2],
                         received[i * 7 + 5], received[i * 7 + 6]);

        char p3 = parity(received[i * 7 + 0], received[i * 7 + 2],
                         received[i * 7 + 4], received[i * 7 + 6]);

        // If at least one parity check is non-zero, an error has occurred.
        if (p1 != '0' || p2 != '0' || p3 != '0')
        {
            // Record that one error has been detected and corrected.
            count++;

            // Combine the parity-check bits into a 3-bit binary number.
            char position[4];
            position[0] = p1;
            position[1] = p2;
            position[2] = p3;
            position[3] = '\0';

            // Convert the binary error position into a decimal index.
            // Subtract 1 because array indexing starts at zero.
            int index = binary_to_digit(position) - 1;

            // Flip the incorrect bit to correct the received code word.
            if (received[i * 7 + index] == '0')
            {
                received[i * 7 + index] = '1';
            }
            else
            {
                received[i * 7 + index] = '0';
            }
        }

        // Extract the original four data bits from the corrected code word.
        // Their positions are b3, b5, b6 and b7.
        for (int j = 0; j < 4; j++)
        {
            switch (j)
            {
                case 0:
                    decoded[i * 4 + j] = received[i * 7 + 2];
                    break;

                case 1:
                    decoded[i * 4 + j] = received[i * 7 + 4];
                    break;

                case 2:
                    decoded[i * 4 + j] = received[i * 7 + 5];
                    break;

                case 3:
                    decoded[i * 4 + j] = received[i * 7 + 6];
                    break;
            }

            // Advance the output position.
            in++;
        }
    }

    // Terminate the decoded binary string.
    decoded[in] = '\0';

    // Return the number of single-bit errors corrected.
    return count;
}