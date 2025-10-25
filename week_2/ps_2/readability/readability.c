// Done on January 20, 2023

#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int calculate_index(string user_text);

int main(void)
{
    string user_text = get_string("Text: ");

    int index = calculate_index(user_text);

    // Print results according to achieved score
    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index > 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

int calculate_index(string user_text)
{
    int letters = 0;
    int spaces = 0;
    int sentences = 0;
    int index = 0;

    for (int i = 0; i < strlen(user_text); i++)
    {
        // Letter counter, tip was to use <ctype.h> library for help
        if (isalpha(user_text[i]))
        {
            letters = letters + 1;
        }

        // Spaces counter
        if (user_text[i] == ' ')
        {
            spaces = spaces + 1;
        }

        // Sentences counter, count all '.', '!' and '?'
        if (user_text[i] == '.' || user_text[i] == '!' || user_text[i] == '?')
        {
            sentences = sentences + 1;
        }
    }

    // Apply Coleman-Liau formula from assignment
    int words = (spaces + 1);
    float L = (float) letters / words * 100;
    float S = (100.00 / words) * sentences;
    float coleman_liau_index = 0.0588 * L - 0.296 * S - 15.8;

    // Make sure to round our result to the next full number. Before this I has ceil, which always rounded UP.
    coleman_liau_index = (int)round(coleman_liau_index);

    return coleman_liau_index;
}