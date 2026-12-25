#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{

    float red, blue, green;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // calcluate each colour in the pixel
            red = image[i][j].rgbtRed;
            green = image[i][j].rgbtGreen;
            blue = image[i][j].rgbtBlue;

            // calcluate the average of the colour for each pixel to make it gray
            image[i][j].rgbtRed = (int) round((red + green + blue) / 3);
            image[i][j].rgbtGreen = (int) round((red + green + blue) / 3);
            image[i][j].rgbtBlue = (int) round((red + green + blue) / 3);
        }
    }

    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    int sepiaRed, sepiaGreen, sepiaBlue;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {

            // the sepia color values should be calculated based on the original color values per
            // the below
            sepiaRed = (int) round(.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen +
                                   .189 * image[i][j].rgbtBlue);

            sepiaGreen = (int) round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen +
                                     .168 * image[i][j].rgbtBlue);

            sepiaBlue = (int) round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen +
                                    .131 * image[i][j].rgbtBlue);

            // if the the colour greater than 255 then make equal to 255
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }

            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }

            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }

            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // make a temprory file to store the image
            int temp;
            temp = image[i][j].rgbtRed;
            image[i][j].rgbtRed = image[i][(width - 1) - j].rgbtRed;
            image[i][(width - 1) - j].rgbtRed = temp;

            temp = image[i][j].rgbtGreen;
            image[i][j].rgbtGreen = image[i][(width - 1) - j].rgbtGreen;
            image[i][(width - 1) - j].rgbtGreen = temp;

            temp = image[i][j].rgbtBlue;
            image[i][j].rgbtBlue = image[i][(width - 1) - j].rgbtBlue;
            image[i][(width - 1) - j].rgbtBlue = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{

    int red, blue, green, average;
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // make a  temporary copy of the image to store the values before applying changes
            // to not modify in other pixels
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            red = 0;
            blue = 0;
            green = 0;
            average = 0;

            for (int b = i - 1; b <= i + 1; b++)
            {
                for (int v = j - 1; v <= j + 1; v++)
                {
                    // if condition to handle middle and corner and edge pixels
                    if (b >= 0 && v >= 0 && b < height && v < width)
                    {
                        red += copy[b][v].rgbtRed;
                        green += copy[b][v].rgbtGreen;
                        blue += copy[b][v].rgbtBlue;
                        average += 1;
                    }
                }
            }

            image[i][j].rgbtRed = (int) round((float) (red) / average);
            image[i][j].rgbtGreen = (int) round((float) (green) / average);
            image[i][j].rgbtBlue = (int) round((float) (blue) / average);
        }
    }
    return;
}
