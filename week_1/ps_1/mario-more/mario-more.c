// Done on January 17, 2023

#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Prompt user for height input between 1 and 8
    int size;
    do
    {
        size = get_int("Height: ");
    }
    while (size < 1 || size > 8);

    int rows;
    int hashtags;
    int spaces;
    // Outer loop: Print new rows
    for (rows = 0; rows < size; rows++)
    {
        // In between loop: Prints spaces before the hashes
        for (spaces = 0; spaces < size - rows - 1; spaces++)
        {
            printf(" ");
        }
        // Inner loop: Print hashes
        for (hashtags = 0; hashtags <= rows; hashtags++)
        {
            printf("#");
        }
        // Add gap between pyramids
        printf("  ");
        // Print hashes, again
        for (hashtags = 0; hashtags <= rows; hashtags++)
        {
            printf("#");
        }
        printf("\n");
    }
}