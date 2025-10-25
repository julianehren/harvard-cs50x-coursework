// Done on January 17, 2023

#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Prompt CC number via get_long()
    long ccnumber;
    do
    {
        ccnumber = get_long("Please enter credit card number: ");
    }
    while (ccnumber < 0);

    // First step: Start with Luhn's Algorithm
    long buffer = ccnumber;

    int step1_last = buffer % 10;
    buffer = buffer / 10;
    int step1_second_last = buffer % 10;
    buffer = buffer / 10;
    int step1_third_last = buffer % 10;
    buffer = buffer / 10;
    int step1_fourth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_fifth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_sixth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_seventh_last = buffer % 10;
    buffer = buffer / 10;
    int step1_eighth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_ninth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_tenth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_eleventh_last = buffer % 10;
    buffer = buffer / 10;
    int step1_twelfth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_thirteenth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_fourteenth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_fifteenth_last = buffer % 10;
    buffer = buffer / 10;
    int step1_sixteenth_last = buffer % 10;

    // Second step: Multiply every other number by 2 and add digits together
    int step2_number8 = 2 * step1_second_last;
    int step2_number8_last = step2_number8 % 10;
    int step2_number8_second_last = step2_number8 / 10;

    int step2_number7 = 2 * step1_fourth_last;
    int step2_number7_last = step2_number7 % 10;
    int step2_number7_second_last = step2_number7 / 10;

    int step2_number6 = 2 * step1_sixth_last;
    int step2_number6_last = step2_number6 % 10;
    int step2_number6_second_last = step2_number6 / 10;

    int step2_number5 = 2 * step1_eighth_last;
    int step2_number5_last = step2_number5 % 10;
    int step2_number5_second_last = step2_number5 / 10;

    int step2_number4 = 2 * step1_tenth_last;
    int step2_number4_last = step2_number4 % 10;
    int step2_number4_second_last = step2_number4 / 10;

    int step2_number3 = 2 * step1_twelfth_last;
    int step2_number3_last = step2_number3 % 10;
    int step2_number3_second_last = step2_number3 / 10;

    int step2_number2 = 2 * step1_fourteenth_last;
    int step2_number2_last = step2_number2 % 10;
    int step2_number2_second_last = step2_number2 / 10;

    int step2_number1 = 2 * step1_sixteenth_last;
    int step2_number1_last = step2_number1 % 10;
    int step2_number1_second_last = step2_number1 / 10;

    // Calculate checksum to verify credit card validity

    int sum_of_multiplied_digits =  step2_number8_last + step2_number8_second_last + step2_number7_last + step2_number7_second_last +
                                    step2_number6_last + step2_number6_second_last + step2_number5_last + step2_number5_second_last +
                                    step2_number4_last + step2_number4_second_last + step2_number3_last + step2_number3_second_last +
                                    step2_number2_last + step2_number2_second_last + step2_number1_last + step2_number1_second_last;
    int sum_of_non_multiplied_digits = step1_last + step1_third_last + step1_fifth_last + step1_seventh_last + step1_ninth_last +
                                       step1_eleventh_last + step1_thirteenth_last + step1_fifteenth_last;
    int checksum = sum_of_non_multiplied_digits + sum_of_multiplied_digits;
    int checksum_modulo = checksum % 10;

    // Calculate Checksum

    printf("Checksum: %i\n", checksum);

    // Get last digit of Checksum

    printf("Checksum_Modulo: %i\n", checksum_modulo);

    // If Checksum = 0, check for length and starting digits for all brands

    if (checksum_modulo == 0)
    {
        if (ccnumber > 339999999999999 && ccnumber < 350000000000000)
        {
            printf("AMEX\n");
        }
        else if (ccnumber > 369999999999999 && ccnumber < 380000000000000)
        {
            printf("AMEX\n");
        }
        else if (ccnumber > 5099999999999999 && ccnumber < 5600000000000000)
        {
            printf("MASTERCARD\n");
        }
        else if (ccnumber > 3999999999999 && ccnumber < 5000000000000)
        {
            printf("VISA\n");
        }
        else if (ccnumber > 3999999999999999 && ccnumber < 5000000000000000)
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
}