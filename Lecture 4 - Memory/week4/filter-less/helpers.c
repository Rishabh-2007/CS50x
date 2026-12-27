#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int avg = (int) round(
                (image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);

            image[i][j].rgbtBlue = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtRed = avg;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    int sepiaRed = 0, sepiaGreen = 0, sepiaBlue = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Compute sepia values
            sepiaRed = (int)round(.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen + .189 * image[i][j].rgbtBlue);
            sepiaGreen = (int)round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen + .168 * image[i][j].rgbtBlue);
            sepiaBlue = (int)round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen + .131 * image[i][j].rgbtBlue);

            if (sepiaRed > 255)
                sepiaRed = 255;
            if (sepiaGreen > 255)
                sepiaGreen = 255;
            if (sepiaBlue > 255)
                sepiaBlue = 255;

            // Update pixel with sepia values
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
    RGBTRIPLE temp[height][width];
    int twidth = 0;
    if (width % 2 == 0)
    {
        twidth = width / 2;
    }
    else
    {
        twidth = width / 2 + 1;
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < twidth; j++)
        {
            // Swap pixels
            temp[i][j] = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = temp[i][j];
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int tempRed = 0, tempGreen = 0, tempBlue = 0, pixelcount = 0;

            for (int t_i = i - 1; t_i <= i + 1; t_i++)
            {
                for (int t_j = j - 1; t_j <= j + 1; t_j++)
                {
                    if (t_i >= 0 && t_i < height && t_j >= 0 && t_j < width)
                    {
                        tempRed += image[t_i][t_j].rgbtRed;
                        tempGreen += image[t_i][t_j].rgbtGreen;
                        tempBlue += image[t_i][t_j].rgbtBlue;
                        pixelcount++;
                    }
                }
            }

            // Inside the j loop, after the neighbor loops
            temp[i][j].rgbtRed = (int) round(tempRed / (float) pixelcount);
            temp[i][j].rgbtGreen = (int) round(tempGreen / (float) pixelcount);
            temp[i][j].rgbtBlue = (int) round(tempBlue / (float) pixelcount);
        }
    }

    // Copy back only after every pixel has been computed
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temp[i][j];
        }
    }

    return;
}
