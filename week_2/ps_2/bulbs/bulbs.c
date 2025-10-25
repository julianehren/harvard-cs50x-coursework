// Done on January 20, 2023

#include <cs50.h>
#include <stdio.h>
#include <string.h>

const int BITS_IN_BYTE = 8;
void print_bulb(int bit);

int main(void)
{
    // TODO
    // Your program must first ask the user for a message using get_string.
    string user_input = get_string("Text: ");

    // Convert the given string into a series of 8-bit binary numbers, one binary number for each character of the string.
    int ascii;
    int binary[BITS_IN_BYTE];
    // This declares that binary shall be an array with enough room for 8 integers.
    // This equals 32 bytes of memory since one integer reserves 4 bytes).

    // To do this, the first sub step will consist of turning the characters of the text string into decimal numbers via ASCII.
    for (int i = 0, n = strlen(user_input); i < n; i++)
    {
        ascii = user_input[i];

        // Next, we'll take our decimal numbers, e.g. 65 (= A), and convert them into equivalent binary numbers (base-2), each using 8 bits.
        for (int j = 7; j >= 0; j--)
        {
            binary[j] = ascii % 2;
            ascii = ascii / 2;
        }

        // Finally, we'll use the pre-made print_bulb function to show our secret light bulb message.
        // Somehow store the variables until they are all saved to binary[], THEN print them out one by one in correct order
        for (int k = 0; k < 8; k++)
        {
            print_bulb(binary[k]);
        }

        printf("\n");
    }
}

void print_bulb(int bit)
{
    if (bit == 0)
    {
        // Dark emoji
        printf("\U000026AB");
    }
    else if (bit == 1)
    {
        // Light emoji
        printf("\U0001F7E1");
    }
}