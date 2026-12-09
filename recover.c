#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define BLOCK_SIZE 512

static bool is_jpeg_header(const uint8_t buffer[BLOCK_SIZE])
{
    return buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
           (buffer[3] & 0xf0) == 0xe0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover IMAGE\n");
        return 1;
    }

    FILE *card = fopen(argv[1], "rb");
    if (card == NULL)
    {
        printf("Could not open %s.\n", argv[1]);
        return 1;
    }

    uint8_t buffer[BLOCK_SIZE];
    FILE *output = NULL;
    char filename[8];
    int image_count = 0;

    while (fread(buffer, sizeof(uint8_t), BLOCK_SIZE, card) == BLOCK_SIZE)
    {
        if (is_jpeg_header(buffer))
        {
            if (output != NULL)
            {
                fclose(output);
            }
            snprintf(filename, sizeof(filename), "%03i.jpg", image_count++);
            output = fopen(filename, "wb");
            if (output == NULL)
            {
                fclose(card);
                return 1;
            }
        }

        if (output != NULL)
        {
            fwrite(buffer, sizeof(uint8_t), BLOCK_SIZE, output);
        }
    }

    if (output != NULL)
    {
        fclose(output);
    }
    fclose(card);
    return 0;
}
