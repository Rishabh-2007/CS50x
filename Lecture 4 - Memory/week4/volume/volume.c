#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// WAV header is always 44 bytes
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // Check correct number of arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open input file
    FILE *input = fopen(argv[1], "rb");
    if (input == NULL)
    {
        printf("Could not open input file.\n");
        return 1;
    }

    // Open output file
    FILE *output = fopen(argv[2], "wb");
    if (output == NULL)
    {
        printf("Could not open output file.\n");
        fclose(input);
        return 1;
    }

    // Convert scaling factor from string to float
    float factor = atof(argv[3]);

    // Copy header (first 44 bytes)
    uint8_t header[HEADER_SIZE];
    fread(header, HEADER_SIZE, 1, input);
    fwrite(header, HEADER_SIZE, 1, output);

    // Read audio samples (16-bit signed integers)
    int16_t sample;

    while (fread(&sample, sizeof(int16_t), 1, input) == 1)
    {
        // Scale sample
        sample = sample * factor;

        // Write modified sample
        fwrite(&sample, sizeof(int16_t), 1, output);
    }

    // Close files
    fclose(input);
    fclose(output);

    return 0;
}
