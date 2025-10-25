// Done on January 20, 2023

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>

float calc_hours(int hours[], int weeks, char output);

int main(void)
{
    int weeks = get_int("Number of weeks taking CS50: ");
    int hours[weeks];

    for (int i = 0; i < weeks; i++)
    {
        hours[i] = get_int("Week %i HW Hours: ", i);
    }

    char output;
    do
    {
        output = toupper(get_char("Enter T for total hours, A for average hours per week: "));
    }
    while (output != 'T' && output != 'A');

    printf("%.1f hours\n", calc_hours(hours, weeks, output));
}

// TODO: complete the calc_hours function
float calc_hours(int hours[], int weeks, char output)
{
    // To add up numbers in an array, you might first want to initialize a variable to zero.
    int sum = 0;
    // After, you’ll want to use a loop that adds each value in the array to that variable.
    for (int i = 0; i < weeks; i++)
    {
        // First total up the hours saved in the array into a new variable.
        sum = sum + hours[i];
    }
    // Then, depending on the value of output, return either this sum, or the average number of hours.
    // chars are ALWAYS referred to by single apostrophs '' (!!!). Using "" will lead to errors!
    if (output == 'T')
    {
        return sum;
    }
    // 'A' should (but doesn’t yet!) print the average hours the user entered.
    // We do not need an "else if" here, because only either 'T' or 'A' will reach this point of the program.
    // Be sure to pay attention to what happens if you divide two ints when calculating the average!
    return (float) sum / weeks;
}