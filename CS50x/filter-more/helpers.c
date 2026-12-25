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

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{

    int red, red1, green, green1, blue, blue1, x, y;

    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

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
            red1 = 0;

            blue = 0;
            blue1 = 0;

            green = 0;
            green1 = 0;

            x = 0;
            y = 0;

            for (int b = i - 1; b <= i + 1; b++)
            {
                for (int v = j - 1; v <= j + 1; v++)
                {
                    // if condition to handle middle and corner and edge pixels
                    if (b >= 0 && v >= 0 && b < height && v < width)
                    {
                        // compute the Gx and Gy value separately
                        red += (copy[b][v].rgbtRed) * Gx[x][y];
                        red1 += (copy[b][v].rgbtRed) * Gy[x][y];

                        green += (copy[b][v].rgbtGreen) * Gx[x][y];
                        green1 += (copy[b][v].rgbtGreen) * Gy[x][y];

                        blue += (copy[b][v].rgbtBlue) * Gx[x][y];
                        blue1 += (copy[b][v].rgbtBlue) * Gy[x][y];
                    }

                    y++;
                }
                y = 0;
                x++;
            }

            // compute each pixel colour using Sobel operator
            image[i][j].rgbtRed = round(((float) sqrt(pow(red, 2) + pow(red1, 2))));

            // check if the pixel colour if greter than 255 before rounding
            if ((float) sqrt(pow(red, 2) + pow(red1, 2)) > 255)
            {
                image[i][j].rgbtRed = 255;
            }

            image[i][j].rgbtGreen = round(((float) sqrt(pow(green, 2) + pow(green1, 2))));

            if ((float) sqrt(pow(green, 2) + pow(green1, 2)) > 255)
            {
                image[i][j].rgbtGreen = 255;
            }

            image[i][j].rgbtBlue = round(((float) sqrt(pow(blue, 2) + pow(blue1, 2))));

            if ((float) sqrt(pow(blue, 2) + pow(blue1, 2)) > 255)
            {
                image[i][j].rgbtBlue = 255;
            }
        }
    }
    return;
}
