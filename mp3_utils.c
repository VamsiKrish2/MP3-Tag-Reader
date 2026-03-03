#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mp3.h"

// Extracting the tag size from ID3v2 bytes
int read_size(unsigned char size_bytes[4])
{
    return (size_bytes[0] << 21) | (size_bytes[1] << 14) | (size_bytes[2] << 7) | (size_bytes[3]);
}

// Validating the file extension & checking for ID3 header
int validate_mp3(const char *filename)
{
    const char *ext = strrchr(filename, '.');

    if(!ext || strcmp(ext, ".mp3") != 0)
    {
        printf("Error: '%s' is not an MP3 file!\n", filename);
        return 0;
    }

    FILE *fp = fopen(filename, "rb");
    if(fp == NULL)
    {
        printf("Error: Cannot open file '%s'\n", filename);
        return 0;
    }

    unsigned char header[3];
    if(fread(header, 1, 3, fp) != 3)
    {        printf("Error: Failed to read header!\n");
        return 0;
    }
    fclose(fp);

    if(strncmp((char*)header, "ID3", 3) != 0)
    {
        printf("Error: No ID3v2 tag found in '%s'\n", filename);
        return 0;
    }
    return 1;
}