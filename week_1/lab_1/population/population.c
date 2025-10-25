// Done on January 17, 2023

#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int size;
    do
    {
        size = get_int("Start size: "); // TODO: Prompt for start size (needs to be at least 9)
    }
    while (size < 9);

    int end;
    do
    {
        end = get_int("End size: "); // TODO: Prompt for end size (needs to be greater or equal starting size)
    }
    while (end < size);

    // "do while" is guaranteed to run at least 1 time, then it checks if true
    // "for" repeats one thing x times, includes counter, could work
    // "while" repeats as long as boolean expression is true

    float years = 0;

    while (size < end)
    {
        size = size + (size / 3) - (size / 4); // Each year, n / 3 new llamas are born, and n / 4 llamas pass away.
        years++; // TODO: Calculate number of years until we reach threshold
    }

    printf("Years: %.0f\n", years); // TODO: Print number of years

}