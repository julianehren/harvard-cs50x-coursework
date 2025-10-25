// Done on January 20, 2023

// Write a function to replace vowels with numbers
// Get practice with strings
// Get practice with command line
// Get practice with switch

#include <cs50.h>
#include <stdio.h>
#include <string.h>

string replace(string input);

int main(int argc, string argv[])
{
    // Your program must accept a single command-line argument. We use two becuase the first argument is already taken by "./no-vowels".
    if (argc == 2)
    {
        string input = argv[1];
        string output = replace(input);
        printf("%s\n", output);
    }
    // If more than one word, return from main a value of 1 (which tends to signify an error).
    else
    {
        printf("1\n");
    }
}

string replace(string input)
{
    string output = input;
    for (int i = 0; i < strlen(input); i++)
    {
        char c = input[i];
        switch (c)
        {
            case 'A':
                output[i] = '6';
                break;
            case 'a':
                output[i] = '6';
                break;
            case 'E':
                output[i] = '3';
                break;
            case 'e':
                output[i] = '3';
                break;
            case 'I':
                output[i] = '1';
                break;
            case 'i':
                output[i] = '1';
                break;
            case 'O':
                output[i] = '0';
                break;
            case 'o':
                output[i] = '0';
                break;
            default:
                output[i] = c;
                break;
        }
    }
    return output;
}