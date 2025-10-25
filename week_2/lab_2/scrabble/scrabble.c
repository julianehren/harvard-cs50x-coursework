// Done on January 19, 2023

#include <ctype.h>
#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Points assigned to each letter of the alphabet
int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int compute_score(string word);

int main(void)
{
    // Get input words from both players
    string word1 = get_string("Player 1: ");
    string word2 = get_string("Player 2: ");

    // Score both words
    int score1 = compute_score(word1);
    int score2 = compute_score(word2);

    // TODO: Print the winner
    if (score1 > score2)
    {
        printf("Player 1 wins!\n");
    }
    else if (score2 > score1)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int compute_score(string word)
{
    // TODO: Compute and return score for string
    int points = 0;
    // Iterate over all charaters in the word
    for (int i = 0; i < strlen(word); i++)
    {
        // We were recommended to use isupper() and islower() but that somehow didn't suit my logic
        word[i] = tolower(word[i]);

        if (word[i] < 123 && word[i] > 96)
        {
            // Figure out how many points each is worth. (Entry 0 = a --> a = ASCII 97, difference of 97)
            // Turns out you can subtract a number from a char like 'a' because implicitly it is a number in ASCII
            // The same way, you can also subtract a character from a character by using POINTS[word[i] - 'a']
            points = points + POINTS[(word[i] - 97)];
        }
    }
    return points;
}