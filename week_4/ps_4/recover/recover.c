// Done on February 9, 2023

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> // Needed for definition of type BYTE

int main(int argc, char *argv[])
{
    // Create a new type of Byte, since we do not use an integer, double, etc.
    typedef uint8_t BYTE;
    // Create a buffer of 512 bytes.
    BYTE buffer[512];
    // Since output of fread is the number of bytes read, defining this variable will later help determine if we reached the end of the file or not.
    int bytes_read = 0;
    // Our counter
    int images_found = 0;
    // We have to make sure that filename has enough memory/characters to fully represent the entire filename!
    // We will use 8, because 000.jpg consists of 7 characters plus 1 NUL character behind it.
    char filename[8];

    // Open memory card
    // FILE *f = fopen(filename, "r");
    FILE *f = fopen(argv[1], "r");

    // Function prototype. Necessary so that we can use it later within if condition.
    FILE *img = NULL;

    if (argc != 2)
    {
        printf("Usage: ./recover IMAGE");
        return 1;
    }

    if (f == NULL)
    {
        printf("./recover card.raw");
        return 1;
    }

    // Repeat until end of memory card
    while (1)
    {
        // Read data from memory card into a buffer of 512 bytes
        bytes_read = fread(buffer, sizeof(BYTE), 512, f);
        // fread(data, size, number, inptr);
        // data: pointer to where to store data you're reading
        // size: size of each element to read
        // number: number of elements to read (512 bytes)
        // inptr: FILE * to read from, r is for reading

        // Look for beginning of jpeg file, i.e. are the first 3 bytes "0xff", "0xd8", "0xff" and the 4th byte starts with "0xe"?
        // If it is start of a new jpeg:
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] == 0xe0 || buffer[3] == 0xe1 || buffer[3] == 0xe2 || buffer[3] == 0xe3 ||
             buffer[3] == 0xe4 || buffer[3] == 0xe5 || buffer[3] == 0xe6 || buffer[3] == 0xe7 ||
             buffer[3] == 0xe8 || buffer[3] == 0xe9 || buffer[3] == 0xeA || buffer[3] == 0xeB ||
             buffer[3] == 0xeC || buffer[3] == 0xeD || buffer[3] == 0xeE || buffer[3] == 0xeF))
        {
            // If it is the first jpeg:
            if (images_found == 0)
            {
                // Make new file with following naming condition: ###.jpg, starting at 000.jpg.
                // Make sure to keep track of how many filenames you have given out
                // sprintf(filename, "%03i.jpg", 2);
                sprintf(filename, "%03i.jpg", images_found);
                // sprintf prints not to terminal but to a string.
                // First parameter: Name of string we want to write to.
                // Second parameter: Format string, print an integer with 3 digits to represent it.
                // Third parameter: Number you want to substitute in (increasing from 0-999), 2 leads to 002.jpg.

                // Open a new file with the just created filename
                // We defined img at the very top so that we can use it here (FILE *img = NULL;)
                img = fopen(filename, "w");
                // First parameter: Name of file we want to open.
                // Second parameter: w is for writing (opposed to r for reading)

                // Start writing 512 bytes to this new file
                fwrite(buffer, sizeof(BYTE), bytes_read, img);
                // fwrite(data, size, number, outptr);
                // data: pointer to the bytes that are to be written to the file
                // size: size of each element to write
                // number: number of elements to write
                // outptr: pointer to file we want to write our data to

                // Increase counter by 1
                images_found = images_found + 1;
            }
            // Else
            else
            {
                // Close file you have been writing to so you can open up new file we want to continue writing to.
                fclose(img);
                sprintf(filename, "%03i.jpg", images_found);
                img = fopen(filename, "w");
                fwrite(buffer, sizeof(BYTE), bytes_read, img);
                images_found = images_found + 1;
            }
        }
        // If already found jpeg, keep writing to it.
        else if (images_found != 0)
        {
            fwrite(buffer, sizeof(BYTE), bytes_read, img);
            if (bytes_read == 0)
            {
                fclose(img);
                fclose(f);
                return 0;
            }
        }
    }
    // Close any remaining files
    fclose(img);
    fclose(f);
}