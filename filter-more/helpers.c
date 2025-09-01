#include "helpers.h"
#include <math.h>
#include <stdio.h>

RGBTRIPLE neighbor_average(int height, int width, int p_with, int p_height,
                           RGBTRIPLE image[height][width]);
BYTE sobel_color_value(int color_values[3][3]);
RGBTRIPLE sobel(int height, int width, int p_height, int p_width, RGBTRIPLE image[height][width]);
void print_img(int height, int width, RGBTRIPLE image[height][width]);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // For each row
    for (int i = 0; i < height; i++)
    {
        // For each pixel in row
        for (int j = 0; j < width; j++)
        {
            // Store each color value as a variable
            BYTE r = image[i][j].rgbtRed;
            BYTE g = image[i][j].rgbtGreen;
            BYTE b = image[i][j].rgbtBlue;

            // Calculate average color value
            BYTE avg = round(((float) r + g + b) / 3);

            // Get adress of original color value for pixel
            BYTE *r_loc = &image[i][j].rgbtRed;
            BYTE *g_loc = &image[i][j].rgbtGreen;
            BYTE *b_loc = &image[i][j].rgbtBlue;

            // Write average color value to adress in memory
            *r_loc = avg;
            *g_loc = avg;
            *b_loc = avg;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // If width is odd number, decrement by 1, as middle pixel cannot be reflected
    int adjusted_width;
    if ((width / 2) % 1 != 0)
    {
        adjusted_width = width - 1;
    }
    else
    {
        adjusted_width = width;
    }

    // For each pixel (i = rows, j columns)
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < adjusted_width / 2; j++)
        {
            // Store column-position of the opposite pixel
            int opposite = width - j - 1;

            // Store positions of pixel to swap
            RGBTRIPLE pixel = image[i][j];
            RGBTRIPLE next_pixel = image[i][opposite];

            // Store memory adress of pixels to swap
            RGBTRIPLE *pixel_loc = &image[i][j];
            RGBTRIPLE *next_loc = &image[i][opposite];

            // Store value of opposite pixel in temp
            RGBTRIPLE temp = *next_loc;

            // Swap
            *next_loc = *pixel_loc;
            *pixel_loc = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE buffer[height][width];

    // Create blurred image in buffer array
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            buffer[i][j] = neighbor_average(height, width, i, j, image);
        }
    }

    // Write buffer array to image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            RGBTRIPLE *pixel_loc = &image[i][j];
            *pixel_loc = buffer[i][j];
        }
    }

    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // Initalize buffer to store sobel-values
    RGBTRIPLE buffer[height][width];

    // For each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Get sobel value and write to buffer
            buffer[i][j] = sobel(height, width, i, j, image);
        }
    }

    // For each pixel in buffer, overwrite to corresponding pixel in original image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            RGBTRIPLE *pixel_loc = &image[i][j];
            *pixel_loc = buffer[i][j];
        }
    }

    return;
}

RGBTRIPLE sobel(int height, int width, int p_height, int p_width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE sobel_pixel;

    // Initialise 2d-array for neighboring color values
    int red_arr[3][3];
    int green_arr[3][3];
    int blue_arr[3][3];

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            // Check for out-of-bounds pixels (row) and set to 0
            if ((p_height - 1 + i) < 0 || (p_height - 1 + i) > (height - 1))
            {
                red_arr[i][j] = 0;
                green_arr[i][j] = 0;
                blue_arr[i][j] = 0;
                continue;
            }

            // Check for out-of-bounds pixels (column) and set to 0
            else if ((p_width - 1 + j) < 0 || (p_width - 1 + j) > (width - 1))
            {
                red_arr[i][j] = 0;
                green_arr[i][j] = 0;
                blue_arr[i][j] = 0;
                continue;
            }
            else
            {
                // Get value of color and add to 2d-array
                red_arr[i][j] = image[p_height - 1 + i][p_width - 1 + j].rgbtRed;
                green_arr[i][j] = image[p_height - 1 + i][p_width - 1 + j].rgbtGreen;
                blue_arr[i][j] = image[p_height - 1 + i][p_width - 1 + j].rgbtBlue;
            }
        }
    }

    sobel_pixel.rgbtRed = sobel_color_value(red_arr);
    sobel_pixel.rgbtGreen = sobel_color_value(green_arr);
    sobel_pixel.rgbtBlue = sobel_color_value(blue_arr);

    return sobel_pixel;
}

BYTE sobel_color_value(int color_values[3][3])
{
    BYTE sobel_value;
    float sobel_calc;

    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    int Gx_sum = 0;
    int Gy_sum = 0;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            // Multiply each color value by corresponding Gx/Gy-value, and add to running sum
            Gx_sum += color_values[i][j] * Gx[i][j];
            Gy_sum += color_values[i][j] * Gy[i][j];
        }
    }

    sobel_calc = sqrt((float) ((float) Gx_sum * Gx_sum) + ((float) Gy_sum * Gy_sum));

    // Set max value to 255, min to 0 and round to int.
    if (sobel_calc > 255)
        sobel_value = 255;
    else if (sobel_calc < 0)
        sobel_value = 0;
    else
        sobel_value = round(sobel_calc);

    return sobel_value;
}

RGBTRIPLE neighbor_average(int height, int width, int p_height, int p_width,
                           RGBTRIPLE image[height][width])
{
    RGBTRIPLE neighbor_average;

    // Initialize variable to keep track of number of neighboring pixels to include in calc
    int neighbor_count = 0;

    // Initalize running sum of values for each color
    int sum_r = 0;
    int sum_g = 0;
    int sum_b = 0;

    // For each row
    for (int i = 0; i < 3; i++)
    {
        // If row is out of bound, continue if true
        if ((p_height - 1 + i) < 0 || (p_height - 1 + i) > (height - 1))
        {
            continue;
        }
        // For each column
        for (int j = 0; j < 3; j++)
        {
            // If column is not out-of-bound, get color values and increment neighbor_count
            if (!((p_width - 1 + j) < 0 || (p_width - 1 + j) > (width - 1)))
            {
                sum_r += image[p_height - 1 + i][p_width - 1 + j].rgbtRed;
                sum_g += image[p_height - 1 + i][p_width - 1 + j].rgbtGreen;
                sum_b += image[p_height - 1 + i][p_width - 1 + j].rgbtBlue;
                neighbor_count++;
            }
        }
    }

    // Calculate averages of neighbor pixels, make sure to round to int
    neighbor_average.rgbtRed = round((float) sum_r / neighbor_count);
    neighbor_average.rgbtGreen = round((float) sum_g / neighbor_count);
    neighbor_average.rgbtBlue = round((float) sum_b / neighbor_count);

    return neighbor_average;
}

void print_img(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j++)
        {
            printf("(%i,%i,%i) ", image[i][j].rgbtBlue, image[i][j].rgbtGreen, image[i][j].rgbtRed);
        }
        printf("\n");
    }
}
