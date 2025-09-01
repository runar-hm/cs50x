#include <cs50.h>
#include <stdio.h>

void make_pyramid_row(int height, int row);
void make_pyramid(int height);

int main(void)
{
    int height = 0;
    do
    {
        height = get_int("How tall do you like your pyramids? ");
    }
    while (height < 1 || height > 9);

    make_pyramid(height);
}

void make_pyramid(int height)
{
    int i;
    for (i = 0; i < height; i++)
    {
        int rownum = i + 1;
        make_pyramid_row(height, rownum);
        printf("\n");
    }
}

void make_pyramid_row(int height, int row)
{
    int spaces = height - row;
    int i;

    // Loop thorugh height of pyramid
    for (i = 0; i < height; i++)
        // Add spaces to start
        if (i < spaces)
        {
            printf(" ");
        }
        else
        {
            printf("#");
        }

    // Space between the walls
    printf("  ");

    // Finish the pyramid
    for (i = 0; i < height; i++)
        if (i < row)
        {
            printf("#");
        }
}
