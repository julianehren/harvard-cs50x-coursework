// Done on January 17, 2023

#include <cs50.h>
#include <stdio.h>

bool prime(int number);

int main(void)
{
    int min;
    do
    {
        min = get_int("Minimum: ");
    }
    while (min < 1);

    int max;
    do
    {
        max = get_int("Maximum: ");
    }
    while (min >= max);

    for (int i = min; i <= max; i++)
    {
        if (prime(i))
        {
            printf("%i\n", i);
        }
    }
}

bool prime(int number)
{
    // TODO
    // We have to specify what happens i
    if (number == 1)
    {
        return false;
    }

    // The easiest way to check if a number is prime, is to try dividing it by every number from 2 up to, but not
    // including, the number itself. If any number divides into it with no remainder, that number is not prime.
    for (int n = 2; n < number; n++)
        // Divide all incoming numbers by two
        if (number %  n == 0)
        {
            return false;
        }
        // If none of the tested numbers register here, we jump to the conclusion of "true" below.
    return true;
}