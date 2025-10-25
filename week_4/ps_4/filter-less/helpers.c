// Done on January 27, 2023

#include "helpers.h"
#include <math.h>
#include <string.h>

// Convert image to grayscale
// Greyscale happens when values at each pixel are the same for each color
// Just calculate average value for each pixel to determine the value each color should take.
// Set each color value to the calculated average. Make sure to round to nearest integer in order to fulfill condition of integer.
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int rgbtGray = round((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);
            // When dividing by three only, an integer division with cutoff happens (before any rounding)! --> Imprecise!
            image[i][j].rgbtRed = rgbtGray;
            image[i][j].rgbtGreen = rgbtGray;
            image[i][j].rgbtBlue = rgbtGray;
        }
    }
    return;
}

// Convert image to sepia. The formula is as follows:
// sepiaRed = 0.393*red + 0.769*green + 0.189*blue
// sepiaGreen = 0.349*red + 0.686*green + 0.168*blue
// sepiaBlue = 0.272*red + 0.534*green + 0.131*blue
// Same rules as above. Also, if a calculated value goes beyond 255, use 255 instead.
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    int sepiaRed = 0;
    int sepiaGreen = 0;
    int sepiaBlue = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sepiaRed = round(0.393 * image[i][j].rgbtRed + 0.769 *  image[i][j].rgbtGreen + 0.189 * image[i][j].rgbtBlue);
            if (sepiaRed > 0xFF)
            {
                sepiaRed = 0xFF;
            }
            sepiaGreen = round(0.349 * image[i][j].rgbtRed + 0.686 *  image[i][j].rgbtGreen + 0.168 * image[i][j].rgbtBlue);
            if (sepiaGreen > 0xFF)
            {
                sepiaGreen = 0xFF;
            }
            sepiaBlue = round(0.272 * image[i][j].rgbtRed + 0.534 *  image[i][j].rgbtGreen + 0.131 * image[i][j].rgbtBlue);
            if (sepiaBlue > 0xFF)
            {
                sepiaBlue = 0xFF;
            }
            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
    return;
}

// Reflect image horizontally
// Swap pixels on horizontally opposite sides. Go through every row.
// Recall from lecture how we implemented swapping two values with a temporary variable!
// tmp = a
// a = b
// b = tmp
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE tmp;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        // If I went up until full width, I would start undoing all previous work once I pass the half way mark of width.
        // Result = No changes at all, image comes out looking exactly the same as before.
        {
            tmp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            // Not image[i][width - 1], because this would always refer to the same static, outermost pixel!
            image[i][width - j - 1] = tmp;
        }
    }
    return;
}

// Blur image (with box blur effect)
// Corners = Average of 4 pixels, Edges = Average of 6 pixels, Inside = Average of 9 pixels (not 8)
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE tmp[height][width];
    // Backup of original data

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float sumRed = 0;
            float sumGreen = 0;
            float sumBlue = 0;
            float counter = 0;

            for (int x = -1; x < 2; x++)
            {
                for (int y = -1; y < 2; y++)
                {
                    if (i + x < 0 || i + x > height - 1)
                    {
                        continue; // Jumps back to top and carries on with next number. Break would stop everything.
                    }
                    if (j + y < 0 || j + y > width - 1)
                    {
                        continue;
                    }
                    sumRed = sumRed + image[i + x][j + y].rgbtRed;
                    sumGreen = sumGreen + image[i + x][j + y].rgbtGreen;
                    sumBlue = sumBlue + image[i + x][j + y].rgbtBlue;
                    counter++;
                }
            }

            tmp[i][j].rgbtRed = round(sumRed / counter);
            tmp[i][j].rgbtGreen = round(sumGreen / counter);
            tmp[i][j].rgbtBlue = round(sumBlue / counter);
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j].rgbtRed = tmp[i][j].rgbtRed;
            image[i][j].rgbtGreen = tmp[i][j].rgbtGreen;
            image[i][j].rgbtBlue = tmp[i][j].rgbtBlue;
        }
    }
    return;
}

/*

OLD CODE V.1
Problem: I changed values in pixels multiple times during the iteration process.
As a result, I used wrong values and lost track of the initial colors in each pixel.

{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Corner pixels --> Average of 4
            if (i == 0 && j == 0) // Top left corner
            {
                image[i][j].rgbtRed = round((   image[i][j].rgbtRed + image[i][j + 1].rgbtRed +
                                                image[i + 1][j].rgbtRed + image[i + 1][j + 1].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( image[i][j].rgbtGreen + image[i][j + 1].rgbtGreen +
                                                image[i + 1][j].rgbtGreen + image[i + 1][j + 1].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  image[i][j].rgbtBlue + image[i][j + 1].rgbtBlue +
                                                image[i + 1][j].rgbtBlue + image[i + 1][j + 1].rgbtBlue) / 4.0);
            }
            else if (i == 0 && j == width) // Top right corner
            {
                image[i][j].rgbtRed = round((   image[i][j - 1].rgbtRed + image[i][j].rgbtRed +
                                                image[i + 1][j - 1].rgbtRed + image[i + 1][j].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( image[i][j - 1].rgbtGreen + image[i][j].rgbtGreen +
                                                image[i + 1][j - 1].rgbtGreen + image[i + 1][j].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  image[i][j - 1].rgbtBlue + image[i][j].rgbtBlue +
                                                image[i + 1][j - 1].rgbtBlue + image[i + 1][j].rgbtBlue) / 4.0);
            }
            else if (i == height && j == 0) // Bottom left corner
            {
                image[i][j].rgbtRed = round((   image[i - 1][j].rgbtRed + image[i - 1][j + 1].rgbtRed +
                                                image[i][j].rgbtRed + image[i][j + 1].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( image[i - 1][j].rgbtGreen + image[i - 1][j + 1].rgbtGreen +
                                                image[i][j].rgbtGreen + image[i][j + 1].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  image[i - 1][j].rgbtBlue + image[i - 1][j + 1].rgbtBlue +
                                                image[i][j].rgbtBlue + image[i][j + 1].rgbtBlue) / 4.0);
            }
            else if (i == height && j == width) // Bottom right corner
            {
                image[i][j].rgbtRed = round((   image[i - 1][j - 1].rgbtRed + image[i - 1][j].rgbtRed +
                                                image[i][j - 1].rgbtRed + image[i][j].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( image[i - 1][j - 1].rgbtGreen + image[i - 1][j].rgbtGreen +
                                                image[i][j - 1].rgbtGreen + image[i][j].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  image[i - 1][j - 1].rgbtBlue + image[i - 1][j].rgbtBlue +
                                                image[i][j - 1].rgbtBlue + image[i][j].rgbtBlue) / 4.0);
            }

            // Edge pixels --> Average of 6
            // Left edge, j = 0
            else if (i > 0 && i < height && j == 0)
            {
                image[i][j].rgbtRed = round((   image[i - 1][j].rgbtRed + image[i - 1][j + 1].rgbtRed +
                                                image[i][j].rgbtRed + image[i][j + 1].rgbtRed +
                                                image[i + 1][j].rgbtRed + image[i + 1][j + 1].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( image[i - 1][j].rgbtGreen + image[i - 1][j + 1].rgbtGreen +
                                                image[i][j].rgbtGreen + image[i][j + 1].rgbtGreen +
                                                image[i + 1][j].rgbtGreen + image[i + 1][j + 1].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  image[i - 1][j].rgbtBlue + image[i - 1][j + 1].rgbtBlue +
                                                image[i][j].rgbtBlue + image[i][j + 1].rgbtBlue +
                                                image[i + 1][j].rgbtBlue + image[i + 1][j + 1].rgbtBlue) / 6.0);
            }
            // Right edge, j = width
            else if (i > 0 && i < height && j == width)
            {
                image[i][j].rgbtRed = round((   image[i - 1][j - 1].rgbtRed + image[i - 1][j].rgbtRed +
                                                image[i][j - 1].rgbtRed + image[i][j].rgbtRed +
                                                image[i + 1][j - 1].rgbtRed + image[i + 1][j].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( image[i - 1][j - 1].rgbtGreen + image[i - 1][j].rgbtGreen +
                                                image[i][j - 1].rgbtGreen + image[i][j].rgbtGreen +
                                                image[i + 1][j - 1].rgbtGreen + image[i + 1][j].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  image[i - 1][j - 1].rgbtBlue + image[i - 1][j].rgbtBlue +
                                                image[i][j - 1].rgbtBlue + image[i][j].rgbtBlue +
                                                image[i + 1][j - 1].rgbtBlue + image[i + 1][j].rgbtBlue) / 6.0);
            }
            // Top edge, i = 0
            else if (i == 0 && j > 0 && j < width)
            {
                image[i][j].rgbtRed = round((   image[i][j - 1].rgbtRed + image[i][j].rgbtRed + image[i][j + 1].rgbtRed +
                                                image[i + 1][j - 1].rgbtRed + image[i + 1][j].rgbtRed + image[i + 1][j + 1].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( image[i][j - 1].rgbtGreen + image[i][j].rgbtGreen + image[i][j + 1].rgbtGreen +
                                                image[i + 1][j - 1].rgbtGreen + image[i + 1][j].rgbtGreen + image[i + 1][j + 1].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  image[i][j - 1].rgbtBlue + image[i][j].rgbtBlue + image[i][j + 1].rgbtBlue +
                                                image[i + 1][j - 1].rgbtBlue + image[i + 1][j].rgbtBlue + image[i + 1][j + 1].rgbtBlue) / 6.0);
            }
            // Bottom edge, i = height
            else if (i == height && j > 0 && j < width)
            {
                image[i][j].rgbtRed = round((   image[height - 1][j - 1].rgbtRed + image[height - 1][j].rgbtRed + image[height - 1][j + 1].rgbtRed +
                                                image[height][j - 1].rgbtRed + image[height][j].rgbtRed + image[height][j + 1].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( image[height - 1][j - 1].rgbtGreen + image[height - 1][j].rgbtGreen + image[height - 1][j + 1].rgbtGreen +
                                                image[height][j - 1].rgbtGreen + image[height][j].rgbtGreen + image[height][j + 1].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  image[height - 1][j - 1].rgbtBlue + image[height - 1][j].rgbtBlue + image[height - 1][j + 1].rgbtBlue +
                                                image[height][j - 1].rgbtBlue + image[height][j].rgbtBlue + image[height][j + 1].rgbtBlue) / 6.0);
            }

            // Center pieces --> Average of 9
            // for (int i = 1; i < height - 1; i++)
            // for (int j = 1; j < width - 1; j++)
            else if (i > 0 && i < height && j > 0 && j < width)
            {
                image[i][j].rgbtRed = round((   image[i-1][j-1].rgbtRed + image[i-1][j].rgbtRed + image[i-1][j+1].rgbtRed +
                                                image[i][j-1].rgbtRed + image[i][j].rgbtRed + image[i][j+1].rgbtRed +
                                                image[i+1][j-1].rgbtRed + image[i+1][j].rgbtRed + image[i+1][j+1].rgbtRed) / 9.0);

                image[i][j].rgbtGreen = round(( image[i-1][j-1].rgbtGreen + image[i-1][j].rgbtGreen + image[i-1][j+1].rgbtGreen +
                                                image[i][j-1].rgbtGreen + image[i][j].rgbtGreen + image[i][j+1].rgbtGreen +
                                                image[i+1][j-1].rgbtGreen + image[i+1][j].rgbtGreen + image[i+1][j+1].rgbtGreen) / 9.0);

                image[i][j].rgbtBlue = round((  image[i-1][j-1].rgbtBlue + image[i-1][j].rgbtBlue + image[i-1][j+1].rgbtBlue +
                                                image[i][j-1].rgbtBlue + image[i][j].rgbtBlue + image[i][j+1].rgbtBlue +
                                                image[i+1][j-1].rgbtBlue + image[i+1][j].rgbtBlue + image[i+1][j+1].rgbtBlue) / 9.0);
            }
        }
        return;
    }
}

OLD CODE V.2
Problem: Although the output image looks just fine, check50 seems not to be happy with the filtering results on a 3x3 and 4x4 image.
Maybe just try a slim code that uses loops next. That will also make it much easier to debug.

{
    RGBTRIPLE original_data[height][width];
    // Keeps track of original values

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            original_data[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Corner pixels --> Average of 4
            if (i == 0 && j == 0) // Top left corner
            {
                image[i][j].rgbtRed = round((   original_data[i][j].rgbtRed + original_data[i][j + 1].rgbtRed +
                                                original_data[i + 1][j].rgbtRed + original_data[i + 1][j + 1].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( original_data[i][j].rgbtGreen + original_data[i][j + 1].rgbtGreen +
                                                original_data[i + 1][j].rgbtGreen + original_data[i + 1][j + 1].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  original_data[i][j].rgbtBlue + original_data[i][j + 1].rgbtBlue +
                                                original_data[i + 1][j].rgbtBlue + original_data[i + 1][j + 1].rgbtBlue) / 4.0);
            }
            else if (i == 0 && j == width) // Top right corner
            {
                image[i][j].rgbtRed = round((   original_data[i][j - 1].rgbtRed + original_data[i][j].rgbtRed +
                                                original_data[i + 1][j - 1].rgbtRed + original_data[i + 1][j].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( original_data[i][j - 1].rgbtGreen + original_data[i][j].rgbtGreen +
                                                original_data[i + 1][j - 1].rgbtGreen + original_data[i + 1][j].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  original_data[i][j - 1].rgbtBlue + original_data[i][j].rgbtBlue +
                                                original_data[i + 1][j - 1].rgbtBlue + original_data[i + 1][j].rgbtBlue) / 4.0);
            }
            else if (i == height && j == 0) // Bottom left corner
            {
                image[i][j].rgbtRed = round((   original_data[i - 1][j].rgbtRed + original_data[i - 1][j + 1].rgbtRed +
                                                original_data[i][j].rgbtRed + original_data[i][j + 1].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( original_data[i - 1][j].rgbtGreen + original_data[i - 1][j + 1].rgbtGreen +
                                                original_data[i][j].rgbtGreen + original_data[i][j + 1].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  original_data[i - 1][j].rgbtBlue + original_data[i - 1][j + 1].rgbtBlue +
                                                original_data[i][j].rgbtBlue + original_data[i][j + 1].rgbtBlue) / 4.0);
            }
            else if (i == height && j == width) // Bottom right corner
            {
                image[i][j].rgbtRed = round((   original_data[i - 1][j - 1].rgbtRed + original_data[i - 1][j].rgbtRed +
                                                original_data[i][j - 1].rgbtRed + original_data[i][j].rgbtRed) / 4.0);
                image[i][j].rgbtGreen = round(( original_data[i - 1][j - 1].rgbtGreen + original_data[i - 1][j].rgbtGreen +
                                                original_data[i][j - 1].rgbtGreen + original_data[i][j].rgbtGreen) / 4.0);
                image[i][j].rgbtBlue = round((  original_data[i - 1][j - 1].rgbtBlue + original_data[i - 1][j].rgbtBlue +
                                                original_data[i][j - 1].rgbtBlue + original_data[i][j].rgbtBlue) / 4.0);
            }

            // Edge pixels --> Average of 6
            // Left edge, j = 0
            else if (i > 0 && i < height && j == 0)
            {
                image[i][j].rgbtRed = round((   original_data[i - 1][j].rgbtRed + original_data[i - 1][j + 1].rgbtRed +
                                                original_data[i][j].rgbtRed + original_data[i][j + 1].rgbtRed +
                                                original_data[i + 1][j].rgbtRed + original_data[i + 1][j + 1].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( original_data[i - 1][j].rgbtGreen + original_data[i - 1][j + 1].rgbtGreen +
                                                original_data[i][j].rgbtGreen + original_data[i][j + 1].rgbtGreen +
                                                original_data[i + 1][j].rgbtGreen + original_data[i + 1][j + 1].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  original_data[i - 1][j].rgbtBlue + original_data[i - 1][j + 1].rgbtBlue +
                                                original_data[i][j].rgbtBlue + original_data[i][j + 1].rgbtBlue +
                                                original_data[i + 1][j].rgbtBlue + original_data[i + 1][j + 1].rgbtBlue) / 6.0);
            }
            // Right edge, j = width
            else if (i > 0 && i < height && j == width)
            {
                image[i][j].rgbtRed = round((   original_data[i - 1][j - 1].rgbtRed + original_data[i - 1][j].rgbtRed +
                                                original_data[i][j - 1].rgbtRed + original_data[i][j].rgbtRed +
                                                original_data[i + 1][j - 1].rgbtRed + original_data[i + 1][j].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( original_data[i - 1][j - 1].rgbtGreen + original_data[i - 1][j].rgbtGreen +
                                                original_data[i][j - 1].rgbtGreen + original_data[i][j].rgbtGreen +
                                                original_data[i + 1][j - 1].rgbtGreen + original_data[i + 1][j].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  original_data[i - 1][j - 1].rgbtBlue + original_data[i - 1][j].rgbtBlue +
                                                original_data[i][j - 1].rgbtBlue + original_data[i][j].rgbtBlue +
                                                original_data[i + 1][j - 1].rgbtBlue + original_data[i + 1][j].rgbtBlue) / 6.0);
            }
            // Top edge, i = 0
            else if (i == 0 && j > 0 && j < width)
            {
                image[i][j].rgbtRed = round((   original_data[i][j - 1].rgbtRed + original_data[i][j].rgbtRed + original_data[i][j + 1].rgbtRed +
                                                original_data[i + 1][j - 1].rgbtRed + original_data[i + 1][j].rgbtRed + original_data[i + 1][j + 1].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( original_data[i][j - 1].rgbtGreen + original_data[i][j].rgbtGreen + original_data[i][j + 1].rgbtGreen +
                                                original_data[i + 1][j - 1].rgbtGreen + original_data[i + 1][j].rgbtGreen + original_data[i + 1][j + 1].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  original_data[i][j - 1].rgbtBlue + original_data[i][j].rgbtBlue + original_data[i][j + 1].rgbtBlue +
                                                original_data[i + 1][j - 1].rgbtBlue + original_data[i + 1][j].rgbtBlue + original_data[i + 1][j + 1].rgbtBlue) / 6.0);
            }
            // Bottom edge, i = height
            else if (i == height && j > 0 && j < width)
            {
                image[i][j].rgbtRed = round((   original_data[height - 1][j - 1].rgbtRed + original_data[height - 1][j].rgbtRed + original_data[height - 1][j + 1].rgbtRed +
                                                original_data[height][j - 1].rgbtRed + original_data[height][j].rgbtRed + original_data[height][j + 1].rgbtRed) / 6.0);

                image[i][j].rgbtGreen = round(( original_data[height - 1][j - 1].rgbtGreen + original_data[height - 1][j].rgbtGreen + original_data[height - 1][j + 1].rgbtGreen +
                                                original_data[height][j - 1].rgbtGreen + original_data[height][j].rgbtGreen + original_data[height][j + 1].rgbtGreen) / 6.0);

                image[i][j].rgbtBlue = round((  original_data[height - 1][j - 1].rgbtBlue + original_data[height - 1][j].rgbtBlue + original_data[height - 1][j + 1].rgbtBlue +
                                                original_data[height][j - 1].rgbtBlue + original_data[height][j].rgbtBlue + original_data[height][j + 1].rgbtBlue) / 6.0);
            }

            // Center pieces --> Average of 9
            // for (int i = 1; i < height - 1; i++)
            // for (int j = 1; j < width - 1; j++)
            else if (i > 0 && i < height && j > 0 && j < width)
            {
                image[i][j].rgbtRed = round((   original_data[i - 1][j - 1].rgbtRed + original_data[i - 1][j].rgbtRed + original_data[i - 1][j + 1].rgbtRed +
                                                original_data[i][j - 1].rgbtRed + original_data[i][j].rgbtRed + original_data[i][j + 1].rgbtRed +
                                                original_data[i + 1][j - 1].rgbtRed + original_data[i + 1][j].rgbtRed + original_data[i + 1][j + 1].rgbtRed) / 9.0);

                image[i][j].rgbtGreen = round(( original_data[i - 1][j - 1].rgbtGreen + original_data[i - 1][j].rgbtGreen + original_data[i - 1][j + 1].rgbtGreen +
                                                original_data[i][j - 1].rgbtGreen + original_data[i][j].rgbtGreen + original_data[i][j + 1].rgbtGreen +
                                                original_data[i + 1][j - 1].rgbtGreen + original_data[i + 1][j].rgbtGreen + original_data[i + 1][j + 1].rgbtGreen) / 9.0);

                image[i][j].rgbtBlue = round((  original_data[i - 1][j - 1].rgbtBlue + original_data[i - 1][j].rgbtBlue + original_data[i-1][j + 1].rgbtBlue +
                                                original_data[i][j - 1].rgbtBlue + original_data[i][j].rgbtBlue + original_data[i][j + 1].rgbtBlue +
                                                original_data[i + 1][j - 1].rgbtBlue + original_data[i + 1][j].rgbtBlue + original_data[i + 1][j + 1].rgbtBlue) / 9.0);
            }
        }
        return;
    }
}

*/