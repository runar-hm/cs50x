#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1],"r");

    // Create output file pointer, and initialize as NULl
    FILE *output = NULL;

    // Create buffer for a block of data
    uint8_t buffer[512];

    int jpg_count = 0;
    char filename[8];

    // While there is still memory to read on card
    while (fread(buffer,1,512,card) == 512)
    {
        sprintf(filename, "%03i.jpg", jpg_count);

        // If buffer is start of new JPG
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) >= 0xe0)
        {
            // If not first jpg in file
            if (jpg_count > 0)
            {
                // Close old file
                fclose(output);
                // And open new
                output = fopen(filename, "w");
                    if (output == NULL)
                    {
                        printf("Could not open file.\n");
                        return 1;
                    }
            }
            // If first jpg in file
            else
            {
                // Open new file
                output = fopen(filename, "w");
                    if (output == NULL)
                    {
                        printf("Could not open file.\n");
                        return 1;
                    }
            }

            // Write buffer to file and increment jpg_count
            fwrite(buffer,1,512,output);
            jpg_count++;
        }
        // Keep writing if output is opened but buffer does not indicate new jpg
        else if (output != NULL)
        {
                fwrite(buffer,1,512,output);
        }
    }
    fclose(output);
    fclose(card);
}
