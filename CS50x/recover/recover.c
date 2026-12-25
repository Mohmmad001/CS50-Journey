#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    int JPEG_SIZE = 512;
    // memory_card file
    FILE *memory_card = fopen(argv[1], "r");

    if (memory_card == NULL)
    {
        printf("can not open the image file\n");
        return 1;
    }

    int i = 0, number = 0;
    bool found = false;

    // make a buffer array had JPEJ_SIZE
    uint8_t buffer[JPEG_SIZE];

    // make a img file
    FILE *img;

    // mallocate space for strings
    char *buffer1 = malloc(8 * sizeof(char));

    while (fread(buffer, 1, JPEG_SIZE, memory_card) == 512)
    {
        found = false;
        // check if the block start wiht JPEG format
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            ((buffer[3] & 0xf0) == 0xe0))
        {
            if (number != 0)
            {
                fclose(img);
            }
            // start wiht 000.jpj file and store it in buffer1
            sprintf(buffer1, "%0.3i.jpg", i);
            // open a file for write has buffer1 name
            img = fopen(buffer1, "w");
            fwrite(buffer, 1, JPEG_SIZE, img);
            found = true;
            number = 1;
            i++;
        }

        else if (found == false && number != 0)
        {
            fwrite(buffer, 1, JPEG_SIZE, img);
        }
    }

    // close files and free the memory
    fclose(memory_card);
    fclose(img);
    free(buffer1);
}
