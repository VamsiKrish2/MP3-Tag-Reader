#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "TagInfo.h"
#include "mp3.h"

// View tag details
void view_tags(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if(fp == NULL)
    {
        printf("Error: Cannot open file '%s'\n", filename);
        return;
    }

    TagInfo tag = {"", "", "", "", "", ""};
    unsigned char header[10];

    if (fread(header, 1, 10, fp) != 10) 
    {
        fclose(fp);
        printf("Error: Failed to read ID3 header\n");
        return;
    }

    while(1)
    {
        char frame_id[5] = {0};
        unsigned char size_bytes[4];
        unsigned short flags;

        if(fread(frame_id, 1, 4, fp) != 4) 
        {
            break;
        }
        if(frame_id[0] == 0) 
        {
            break;
        }
        if(fread(size_bytes, 1, 4, fp) != 4) 
        {
            break;
        }
        if(fread(&flags, 1, 2, fp) != 2) 
        {
            break;
        }

        int size = read_size(size_bytes);
        if(size <= 0) 
        {
            break;
        }
        char *data = (char*)malloc(size + 1);
        if(!data) 
        { 
            fclose(fp); 
            return; 
        }

        if(fread(data, 1, size, fp) != (size_t)size) 
        { 
            free(data);
            break; 
        }
        data[size] = '\0';

        // Decoding the known mp3 metadata
        int offset = (data[0] == 1) ? 3 : 1; //Using the unary operator

        if(strcmp(frame_id, "TIT2") == 0)
        {
            strncpy(tag.title, data + offset, sizeof(tag.title)-1);
        }
        else if(strcmp(frame_id, "TPE1") == 0)
        {
            strncpy(tag.artist, data + offset, sizeof(tag.artist)-1);
        }
        else if(strcmp(frame_id, "TALB") == 0)
        {
            strncpy(tag.album, data + offset, sizeof(tag.album)-1);
        }
        else if(strcmp(frame_id, "TYER") == 0 || strcmp(frame_id, "TDRC") == 0)
        {
            strncpy(tag.year, data + offset, sizeof(tag.year)-1);
        }
        else if(strcmp(frame_id, "COMM") == 0)
        {
            int i = 4;
            while (i < size && data[i] != '\0') 
            {
                i++;
            }
            if (i + 1 < size)
            {
                strncpy(tag.comment, data + i + 1, sizeof(tag.comment)-1);
            }
        }
        else if(strcmp(frame_id, "TCON") == 0)
        {
            strncpy(tag.genre, data + offset, sizeof(tag.genre)-1);
        }
        free(data);
    }
    fclose(fp);
    printf("------------------------------------------------------------\n");
    printf("           MP3 Tag Reader and Editor \n");
    printf("------------------------------------------------------------\n");
    printf("Title     : %s\n", tag.title);
    printf("Artist    : %s\n", tag.artist);
    printf("Album     : %s\n", tag.album);
    printf("Year      : %s\n", tag.year);
    printf("Music     : %s\n", tag.genre);
    printf("Comment   : %s\n", tag.comment);
    printf("------------------------------------------------------------\n");
}