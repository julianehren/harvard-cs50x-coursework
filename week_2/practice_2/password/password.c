// Done on January 20, 2023

// Check that a password has at least one lowercase letter, uppercase letter, number and symbol
// Practice iterating through a string
// Practice using the ctype library

#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

bool valid(string password);

int main(void)
{
    string password = get_string("Enter your password: ");
    if (valid(password))
    {
        printf("Your password is valid!\n");
    }
    else
    {
        printf("Your password needs at least one uppercase letter, lowercase letter, number and symbol\n");
    }
}

// TODO: Complete the Boolean function below

bool valid(string password)
{
    bool lowercase = false; // Equals Ascii integers from 97-122
    bool uppercase = false; // Equals Ascii integers from 65-90
    bool number = false;    // Equals Ascii integers from 48-57
    bool symbol = false;    // Equals Ascii integers from 33-47

    for (int i = 0; i < strlen(password); i++)
    {
        int ascii_number = password[i];
        if (ascii_number < 123 && ascii_number > 96)    // Here I could have used: if (islower(password[i])) from the <ctype.h> library
        {
            lowercase = true;
        }
        if (ascii_number < 91 && ascii_number > 64)     // Here I could have used: if (!isupper(password[i])) from the <ctype.h> library
        {
            uppercase = true;
        }
        if (ascii_number < 58 && ascii_number > 47)     // Here I could have used: if (!isdigit(password[i])) from the <ctype.h> library
        {
            number = true;
        }
        if (ascii_number < 48 && ascii_number > 32)     // Here I could have used: if (!isalnum(password[i])) from the <ctype.h> library
        {
            symbol = true;
        }
        //If all booleans are true at the end of the function, it means all criteria are met, and you would return true.
        if (lowercase == true && uppercase == true && number == true && symbol == true)
        {
            return true;
        }
    }
    return false;
}