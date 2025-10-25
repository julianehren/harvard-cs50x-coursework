// Done on January 26, 2023

#include "helpers.h"

void colorize(int height, int width, RGBTRIPLE image[height][width])
// TODO: Change all black pixels to a color of your choosing
// If we were to save the first pixel as RGBTRIPLE pixel = image[0][0] we could then access
// each of the individual colors of pixel as pixel.rgbtBlue, pixel.rgbtGreen, and pixel.rgbtRed.
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (image[i][j].rgbtRed == 0x00 && image[i][j].rgbtGreen == 0x00 && image[i][j].rgbtBlue == 0x00)
            {
                image[i][j].rgbtRed = 0x91;
                image[i][j].rgbtGreen = 0x46;
                image[i][j].rgbtBlue = 0xFF;
            }
        }
    }
}